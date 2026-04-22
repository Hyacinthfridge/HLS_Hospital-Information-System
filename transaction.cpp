#include "transaction.h"
#include "scan.h"
#include "department.h"
#include "doctor.h"
#include "patient.h"
#include "ward.h"
#include "record.h"
#include "drug.h"
#include <stdio.h>

Transaction* pTransFront = NULL;
Transaction* pTransRear = NULL;
static int g_nextTransId = 1;
// transaction.cpp
const char* fTrans = "transaction.txt";

void LoadTransactionFromFile() {
    // 清空现有链表
    Transaction* tmp;
    while (pTransFront != NULL) {
        tmp = pTransFront;
        pTransFront = pTransFront->next;
        free(tmp);
    }
    pTransRear = NULL;

    FILE* f = fopen(fTrans, "r");
    if (f == NULL) {
        printf("流水文本文件 %s 不存在，将使用空列表。\n", fTrans);
        return;
    }

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue;

        Transaction* newTrans = (Transaction*)malloc(sizeof(Transaction));
        memset(newTrans, 0, sizeof(Transaction));

        long long timeTemp, amountTemp;
        int typeInt, subTypeInt;
        int fields = sscanf(line, "%d\t%lld\t%d\t%d\t%lld\t%[^\n]",
            &newTrans->id,
            &timeTemp,
            &typeInt,
            &subTypeInt,
            &amountTemp,
            newTrans->description);

        if (fields != 6) {
            printf("警告：流水文件格式错误，跳过一行。\n");
            free(newTrans);
            continue;
        }

        newTrans->time = (time_t)timeTemp;
        newTrans->type = (TransType)typeInt;
        newTrans->subType = (TransSubType)subTypeInt;
        newTrans->amount = (Money)amountTemp;
        newTrans->next = NULL;

        if (pTransFront == NULL) {
            pTransFront = pTransRear = newTrans;
        }
        else {
            pTransRear->next = newTrans;
            pTransRear = newTrans;
        }

        if (newTrans->id >= g_nextTransId) g_nextTransId = newTrans->id + 1;
    }
    fclose(f);
}

bool SaveTransactionToFile() {
    FILE* f = fopen(fTrans, "w");
    if (f == NULL) {
        printf("无法保存流水文件 %s！\n", fTrans);
        return false;
    }
    Transaction* p = pTransFront;
    while (p != NULL) {
        fprintf(f, "%d\t%lld\t%d\t%d\t%lld\t%s\n",
            p->id,
            (long long)p->time,
            (int)p->type,
            (int)p->subType,
            (long long)p->amount,
            p->description);
        p = p->next;
    }
    fclose(f);
    return true;
}

Transaction* AddTransaction(TransType type, TransSubType subType, Money amount, const char* desc) {
    Transaction* newTrans = (Transaction*)malloc(sizeof(Transaction));
    memset(newTrans, 0, sizeof(Transaction));
    newTrans->id = g_nextTransId++;
    newTrans->time = getCurrTime();
    newTrans->type = type;
    newTrans->subType = subType;
    newTrans->amount = amount;
    strncpy(newTrans->description, desc, LONG_STR_LENGTH - 1);
    newTrans->next = NULL;

    if (pTransFront == NULL) {
        pTransFront = pTransRear = newTrans;
    }
    else {
        pTransRear->next = newTrans;
        pTransRear = newTrans;
    }
    return newTrans;
}

// ---------- 报表统计函数实现 ----------

void PrintFinancialReport(time_t start, time_t end) {
    Money totalIncome = 0, totalExpense = 0;
    Money subIncome[5] = { 0 }, subExpense[5] = { 0 };
    const char* subNames[] = { "挂号费", "处方费", "住院预缴", "药品采购", "其他" };

    Transaction* p = pTransFront;
    int count = 0;
    while (p != NULL) {
        if (p->time >= start && p->time <= end) {
            count++;
            if (p->type == TRANS_INCOME) {
                totalIncome += p->amount;
                if (p->subType <= SUB_OTHER) subIncome[p->subType] += p->amount;
            }
            else {
                totalExpense += p->amount;
                if (p->subType <= SUB_OTHER) subExpense[p->subType] += p->amount;
            }
        }
        p = p->next;
    }

    printf("\n========== 财务流水报表 ==========\n");
    printf("统计时间段内共 %d 笔交易\n", count);
    printf("总收入："); PrintMoney(totalIncome); printf("\n");
    printf("总支出："); PrintMoney(totalExpense); printf("\n");
    printf("净收入："); PrintMoney(totalIncome - totalExpense); printf("\n");

    printf("\n--- 收入明细 ---\n");
    for (int i = 0; i <= SUB_OTHER; i++) {
        if (subIncome[i] > 0) {
            printf("%s：", subNames[i]); PrintMoney(subIncome[i]); printf("\n");
        }
    }

    printf("\n--- 支出明细 ---\n");
    for (int i = 0; i <= SUB_OTHER; i++) {
        if (subExpense[i] > 0) {
            printf("%s：", subNames[i]); PrintMoney(subExpense[i]); printf("\n");
        }
    }
    printf("==================================\n");
}

void PrintWardUsageReport() {
    printf("\n========== 病房床位使用状况 ==========\n");
    Ward* ward = pWardFront ? pWardFront->next : NULL;
    int totalBeds = 0, usedBeds = 0;
    while (ward != NULL) {
        PrintWardInfo(ward, true, false);
        totalBeds += ward->totalBedCount;
        usedBeds += ward->currentPatientCount;
        ward = ward->next;
    }
    printf("总床位数：%d，已占用：%d，空闲：%d，入住率：%.2f%%\n",
        totalBeds, usedBeds, totalBeds - usedBeds,
        totalBeds ? (usedBeds * 100.0 / totalBeds) : 0);
    printf("======================================\n");
}

// 辅助结构用于排序
typedef struct {
    Doctor* doc;
    int regCount;       // 挂号总数
    int finishedCount;  // 已完成就诊数
} DocBusyInfo;

static int cmpDocBusy(const void* a, const void* b) {
    return ((DocBusyInfo*)b)->regCount - ((DocBusyInfo*)a)->regCount;
}

void PrintDoctorBusyReport() {
    // 收集所有医生
    Doctor* docs[MAX_DOC_CNT];
    int docCount = 0;
    Doctor* d = pDocFront ? pDocFront->next : NULL;
    while (d != NULL) {
        docs[docCount++] = d;
        d = d->next;
    }

    DocBusyInfo* info = (DocBusyInfo*)malloc(docCount * sizeof(DocBusyInfo));
    for (int i = 0; i < docCount; i++) {
        info[i].doc = docs[i];
        info[i].regCount = 0;
        info[i].finishedCount = 0;
    }

    // 统计归档的挂号记录（已完成和已过期）
    RR* rr = prrFront ? prrFront->next : NULL;
    while (rr != NULL) {
        for (int i = 0; i < docCount; i++) {
            if (rr->docId == info[i].doc->id) {
                info[i].regCount++;
                if (rr->state == 1) info[i].finishedCount++;
                break;
            }
        }
        rr = rr->next;
    }

    // 排序
    qsort(info, docCount, sizeof(DocBusyInfo), cmpDocBusy);

    printf("\n========== 医生繁忙程度（按挂号总数排序） ==========\n");
    printf("%-6s %-10s %-8s %-8s %s\n", "ID", "姓名", "科室", "总挂号", "已完成");
    for (int i = 0; i < docCount; i++) {
        Department* dep = FindDepByID(info[i].doc->departmentID);
        printf("%04d  %-10s %-8s %-8d %-8d\n",
            info[i].doc->id, info[i].doc->name,
            dep ? dep->name : "未知",
            info[i].regCount, info[i].finishedCount);
    }
    printf("=====================================================\n");
    free(info);
}

void PrintMedicineSalesReport() {
    printf("\n========== 药品销量统计 ==========\n");
    // 统计处方中每种药品的总开药量
    typedef struct { Drug* drug; int totalQty; Money totalAmount; } DrugSales;
    DrugSales sales[MAX_MEDICINE_CNT];
    int salesCount = 0;

    // 初始化所有药品
    Drug* d = pDrugFront ? pDrugFront->next : NULL;
    while (d != NULL && salesCount < MAX_MEDICINE_CNT) {
        sales[salesCount].drug = d;
        sales[salesCount].totalQty = 0;
        sales[salesCount].totalAmount = 0;
        salesCount++;
        d = d->next;
    }

    // 遍历所有处方记录（已付款的）
    MR* mr = pmrFront ? pmrFront->next : NULL;
    while (mr != NULL) {
        if (mr->payed >= 1) { // 已付款或已取药
            for (int i = 0; i < mr->medCnt; i++) {
                for (int j = 0; j < salesCount; j++) {
                    if (sales[j].drug->id == mr->medList[i]) {
                        sales[j].totalQty += mr->medCntList[i];
                        sales[j].totalAmount += sales[j].drug->price * mr->medCntList[i];
                        break;
                    }
                }
            }
        }
        mr = mr->next;
    }

    // 按销量排序
    for (int i = 0; i < salesCount - 1; i++) {
        for (int j = i + 1; j < salesCount; j++) {
            if (sales[j].totalQty > sales[i].totalQty) {
                DrugSales temp = sales[i];
                sales[i] = sales[j];
                sales[j] = temp;
            }
        }
    }

    printf("|%-5s  %-8s  %-6s  %-6s  %-8s\n",
        "ID", "名称", "销量", "库存", "销售额");

    for (int i = 0; i < salesCount; i++) {
        if (sales[i].totalQty > 0) {
            printf("|%04d   %-8s  %-6d  %-6d  ",
                sales[i].drug->id,
                sales[i].drug->name,
                sales[i].totalQty,sales[i].drug->stock);

            PrintMoney(sales[i].totalAmount); printf("\n");

        }
    }
    printf("==================================\n");
}