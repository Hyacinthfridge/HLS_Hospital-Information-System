// ---------- 导入TXT数据 ----------
#include "imp.h"

// 清空科室链表（保留头节点）
static void ClearDepartmentList(void) {
    Department* cur = pDepFront;
    while (cur != NULL) {
        Department* next = cur->next;
        free(cur);
        cur = next;
    }
    _alloc(pDepFront, Department);
    pDepRear = pDepFront;
    pDepTmp = NULL;
}

// 清空医生链表
static void ClearDoctorList(void) {
    Doctor* cur = pDocFront;
    while (cur != NULL) {
        Doctor* next = cur->next;
        free(cur);
        cur = next;
    }
    _alloc(pDocFront, Doctor);
    pDocRear = pDocFront;
    pDocTmp = NULL;
}

// 清空患者链表
static void ClearPatientList(void) {
    Patient* cur = pPatFront;
    while (cur != NULL) {
        Patient* next = cur->next;
        free(cur);
        cur = next;
    }
    _alloc(pPatFront, Patient);
    pPatRear = pPatFront;
    pPatTmp = NULL;
}

// 清空药品链表
static void ClearDrugList(void) {
    Drug* cur = pDrugFront;
    while (cur != NULL) {
        Drug* next = cur->next;
        free(cur);
        cur = next;
    }
    _alloc(pDrugFront, Drug);
    pDrugRear = pDrugFront;
    pDrugTmp = NULL;
}

// 清空病房链表
static void ClearWardList(void) {
    Ward* cur = pWardFront;
    while (cur != NULL) {
        Ward* next = cur->next;
        free(cur);
        cur = next;
    }
    _alloc(pWardFront, Ward);
    pWardRear = pWardFront;
    pWardTmp = NULL;
}

// 解析时间字符串 "HH:MM" 为当天的 time_t（只取小时分钟，日期使用当前系统日期）
static time_t parseTimeStr(const char* timeStr) {
    int hour, minute;
    sscanf(timeStr, "%d:%d", &hour, &minute);
    time_t now = getCurrTime();
    struct tm tmNow;
    LocalTime(&tmNow, &now);
    tmNow.tm_hour = hour;
    tmNow.tm_min = minute;
    tmNow.tm_sec = 0;
    return mktime(&tmNow);
}

void ImportBaseDataFromTXT(void) {
    const char* file_init = "init_data.txt";
    FILE* fp = fopen(file_init, "r");
    if (fp == NULL) {
        printf("文件 %s 打开失败，请检查文件是否存在！\n", file_init);
        _pause();
        return;
    }

    // 清空现有数据
    ClearDepartmentList();
    ClearDoctorList();
    ClearPatientList();
    ClearDrugList();
    ClearWardList();

    char line[512];
    int lineNum = 0;
    int section = 0; // 0:未知 1:DEPARTMENT 2:DOCTOR 3:PATIENT 4:DRUG 5:WARD

    while (fgets(line, sizeof(line), fp)) {
        lineNum++;
        // 去除换行符
        line[strcspn(line, "\n")] = '\0';
        // 跳过空行
        if (strlen(line) == 0) continue;

        // 检查节标记
        if (line[0] == '#') {
            if (strcmp(line, "#DEPARTMENT") == 0) section = 1;
            else if (strcmp(line, "#DOCTOR") == 0) section = 2;
            else if (strcmp(line, "#PATIENT") == 0) section = 3;
            else if (strcmp(line, "#DRUG") == 0) section = 4;
            else if (strcmp(line, "#WARD") == 0) section = 5;
            else {
                printf("警告：未知节标记 %s，跳过\n", line);
                section = 0;
            }
            continue;
        }

        // 根据当前节解析
        switch (section) {
        case 1: { // 科室
            short id;
            char name[NAME_LENGTH], tele[SHORT_STR_LENGTH], desc[LONG_STR_LENGTH];
            int n = sscanf(line, "%hd %s %s %[^\n]", &id, name, tele, desc);
            if (n < 3) {
                printf("科室数据格式错误，行 %d: %s\n", lineNum, line);
                break;
            }
            if (n == 3) desc[0] = '\0'; // 无备注
            // 调用添加函数（注意AddDep会交互式，我们需要直接添加节点）
            // 直接手动添加节点，绕过交互
            Department* newDep;
            _alloc(newDep, Department);
            newDep->id = id;
            strcpy(newDep->name, name);
            strcpy(newDep->teleNumber, tele);
            strcpy(newDep->description, desc);
            newDep->next = NULL;
            pDepRear->next = newDep;
            pDepRear = newDep;
            break;
        }
        case 2: { // 医生
            short id, depId;
            char name[NAME_LENGTH], duty[SHORT_STR_LENGTH], startTime[6], endTime[6], pass[SHORT_STR_LENGTH];
            int n = sscanf(line, "%hd %s %s %hd %5s %5s %s",
                &id, name, duty, &depId, startTime, endTime, pass);
            if (n < 7) {
                printf("医生数据格式错误，行 %d: %s\n", lineNum, line);
                break;
            }
            Doctor* newDoc;
            _alloc(newDoc, Doctor);
            newDoc->id = id;
            strcpy(newDoc->name, name);
            strcpy(newDoc->duty, duty);
            newDoc->departmentID = depId;
            newDoc->workTime[0] = parseTimeStr(startTime);
            newDoc->workTime[1] = parseTimeStr(endTime);
            strcpy(newDoc->password, pass);
            newDoc->next = NULL;
            pDocRear->next = newDoc;
            pDocRear = newDoc;
            break;
        }
        case 3: { // 患者
            short id, gender;
            char name[NAME_LENGTH], tele[SHORT_STR_LENGTH], addr[LONG_STR_LENGTH], pmh[LONG_STR_LENGTH], pass[SHORT_STR_LENGTH];
            int n = sscanf(line, "%hd %s %hd %s %s %s %s",
                &id, name, &gender, tele, addr, pmh, pass);
            if (n < 7) {
                printf("患者数据格式错误，行 %d: %s\n", lineNum, line);
                break;
            }
            Patient* newPat;
            _alloc(newPat, Patient);
            newPat->id = id;
            strcpy(newPat->name, name);
            newPat->gender = gender;
            strcpy(newPat->teleNumber, tele);
            strcpy(newPat->homeAddress, addr);
            strcpy(newPat->PMH, pmh);
            strcpy(newPat->password, pass);
            newPat->wardID = -1;
            newPat->reminAR = 0;
            newPat->next = NULL;
            pPatRear->next = newPat;
            pPatRear = newPat;
            break;
        }
        case 4: { // 药品
            short id, depId, stock;
            char name[NAME_LENGTH], trade[NAME_LENGTH], alt[NAME_LENGTH], desc[LONG_STR_LENGTH];
            double priceYuan;
            int n = sscanf(line, "%hd %s %s %s %hd %lf %hd %[^\n]",
                &id, name, trade, alt, &stock, &priceYuan, &depId, desc);
            if (n < 7) {
                printf("药品数据格式错误，行 %d: %s\n", lineNum, line);
                break;
            }
            if (n == 7) desc[0] = '\0';
            Drug* newDrug;
            _alloc(newDrug, Drug);
            newDrug->id = id;
            strcpy(newDrug->name, name);
            strcpy(newDrug->tradeName, trade);
            strcpy(newDrug->altName, alt);
            newDrug->stock = stock;
            newDrug->price = (Money)round(priceYuan * 100);
            newDrug->departmentID = depId;
            strcpy(newDrug->description, desc);
            newDrug->next = NULL;
            pDrugRear->next = newDrug;
            pDrugRear = newDrug;
            break;
        }
        case 5: { // 病房
            short id, type, depId;
            int n = sscanf(line, "%hd %hd %hd", &id, &type, &depId);
            if (n < 3) {
                printf("病房数据格式错误，行 %d: %s\n", lineNum, line);
                break;
            }
            Ward* newWard;
            _alloc(newWard, Ward);
            newWard->id = id;
            newWard->type = type;
            newWard->departmentID = depId;
            for (int i = 0; i < MAX_BED_CNT; i++) newWard->beds[i] = -1;
            newWard->totalBedCount = MAX_BED_CNT;
            newWard->currentPatientCount = 0;
            newWard->next = NULL;
            pWardRear->next = newWard;
            pWardRear = newWard;
            break;
        }
        default:
            // 未定义节，忽略
            break;
        }
    }

    fclose(fp);
    printf("基础数据导入完成！\n");
    int count = 0;
    Patient* tmp = pPatFront->next;
    while (tmp) { count++; tmp = tmp->next; }
    printf("实际导入患者数量：%d\n", count);
    _pause();
}