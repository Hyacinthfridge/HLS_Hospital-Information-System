#include "medicineSys.h"

MR* createPrescription(Doctor* doc,Patient* pat, CR* cr) {
	if (doc == NULL || pat == NULL || cr == NULL) {
		printf("开处方失败：患者/医生/问诊记录不能为空！\n");
		return NULL;
	}
	Department* dep = FindDepByID(doc->departmentID);
	if (dep == NULL) {
		printf("开处方失败：医生科室不存在！\n");
		return NULL;
	}
	Drug* drugs[MAX_MEDICINE_CNT];
	int op; short cnt;
	short medList[MAX_MEDICINE_CNT];
	Drug* medTmpList[MAX_MEDICINE_CNT];
	int medCntList[MAX_MEDICINE_CNT];
	int p = 0;
	int drugs_siz = FindAllDrugByDepartment(dep, drugs, true);
	if (drugs_siz <= 0) {
		printf("当前无可用药品，无法开具处方！\n");
		return NULL;
	}
	PRINT_DIV_THICK();
	printf("|    可用药品列表：\n");
	for (int i = 0; i < drugs_siz; i++) {
		printf("|    %d.%s（库存：%d）\n", i + 1, drugs[i]->name, drugs[i]->stock);
	}
	PRINT_DIV_THICK();
	do {
		op = ScanOption("请选择要添加的药品：", '1', '0' + drugs_siz) - '1';
		bool flag = false;
		//检查是否已经开过这种药
		for (int i = 0; i < p; i++) {
			if (drugs[op]->id == medList[i]) {
				flag = true;
				if (ScanBoolean("您已开过这种药，是否修改药物数量？(y/n)")) {

					while (1) {
						ScanShort("请输入发药数量（注：发药不得超过100盒，不得少于1盒）：", &cnt, false);
						if (cnt >= 1 && cnt <= 100) break;
						printf("发药数量不合法，请重新输入！");
					}
					if (checkDrugValid(drugs[op], cnt)) {
						medList[i] = drugs[op]->id;
						medCntList[i] = cnt;
					}
					break;
				}
			}
		}
		if (flag)continue;
		while (1) {
			ScanShort("请输入发药数量（注：发药不得超过100盒，不得少于1盒）：", &cnt, false);
			if (cnt >= 1 && cnt <= 100) break;
			printf("发药数量不合法，请重新输入！");
		}
		if (checkDrugValid(drugs[op], cnt)) {
			medList[p] = drugs[op]->id;
			medTmpList[p] = drugs[op];
			medCntList[p] = cnt;
			p++;
		}
	} while (ScanBoolean("需要继续添加药品吗？(y/n)"));
	MR* record = AddMR(pat->id, doc->id, medList, medCntList, p, cr->id, getCurrTime());
	if (record == NULL) {
		printf("处方开具失败！请联系管理员\n");
		return NULL;
	}
	printf("处方开具成功！\n");
	if (ScanBoolean("是否查看处方记录？(y/n)")) {
		PrintMR(record, true);
	}
	return record;
}

void patViewPrescription(Patient* pat) {
	if (pat == NULL) {
		printf("患者信息不能为空！\n");
		_pause();
		return;
	}

	// 存放该患者的所有处方
	MR* recs[MAX_REC_CNT];
	// 获取处方数量
	int recs_siz = FindMRByPat(pat->id, recs);

	clear();
	PRINT_DIV_THICK();
	printf("|    患者【%s】的处方记录列表\n", pat->name);
	PRINT_DIV_THICK();

	// 无处方
	if (recs_siz == 0) {
		printf("|    暂无处方记录！\n");
		PRINT_DIV_THICK();
		_pause();
		return;
	}

	// 打印所有处方
	printf("|    共找到 %d 条处方记录：\n\n", recs_siz);
	for (int i = 0; i < recs_siz; i++) {
		printf("| -------- 第 %d 条处方 --------\n", i + 1);
		PrintMR(recs[i], false);
		printf("\n");
	}

	PRINT_DIV_THICK();
	_pause();
}

void menu_drug() {
	char pass[SHORT_STR_LENGTH];
	ScanText("请输入药房医生密钥：", pass, SHORT_STR_LENGTH);
	if (strcmp(pass, DRUG_PASS) != 0) {
		printf("密钥错误！\n");
		sleep(500);
		return;
	}
	printf("密钥正确！\n");
	sleep(500);
	clear();
	short tid;
	char op;
	bool flag;
	short cnt;
	CR* currCR;
	MR* currMR;
	Drug* currDrug;
	bool succStockOut;
	int failPos = -1;
	while (1) {
		succStockOut = true;
		failPos = -1;
		currCR = NULL;
		drugLowWarning();
		PRINT_DIV_THICK();
		printf("|    药房管理系统\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.查询药品信息\n");
		printf("|   2.浏览全部\n");
		printf("|   3.药品入库\n");
		printf("|   4.药品出库\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '4');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			ScanShort("请输入药品ID：", &tid, true);
			pDrugTmp = FindDrug(tid);
			if (pDrugTmp == NULL) {
				printf("没找到该ID对应的药品\n");
			}
			else {
				PrintDrugInfo(pDrugTmp, true);
				pDrugTmp = NULL;
			}
			_pause();
			break;
		case '2':
			PrintAllDrugInfo();
			_pause();
			break;
		case '3':
			ScanShort("请输入药品ID：", &tid, true);
			pDrugTmp = FindDrug(tid);
			if (pDrugTmp == NULL) {
				printf("没找到该ID对应的药品\n");
			}
			else {
				printf("%s（库存：%d）\n", pDrugTmp->name, pDrugTmp->stock);
				ScanShort("请输入入库数量（1~9999）", &cnt, false);
				if (pDrugTmp->price * cnt > currHospitalMoney) {
					printf("医院运营资金不足！请不要让医院破产！\n");
					printf("您入库的药品总金额："); PrintMoney((pDrugTmp->price * cnt)); printf("\n");
					printf("医院的运营资金："); PrintMoney(currHospitalMoney); printf("\n");
					_pause();
					break;
				}
				if (stockIn(pDrugTmp, cnt)) {
					printf("入库成功！\n");
					char desc[LONG_STR_LENGTH];
					sprintf(desc, "药品入库，药品ID:%04d 数量:%d", pDrugTmp->id, cnt);
					AddTransaction(TRANS_EXPENSE, SUB_DRUG_IN, pDrugTmp->price * cnt, desc);
					currHospitalMoney -= pDrugTmp->price * cnt;
					printf("%s（库存：%d）\n", pDrugTmp->name, pDrugTmp->stock);
					_pause();
				}
				else {
					printf("入库失败！\n此次修改将被撤销\n");
					_pause();
				}
				pDrugTmp = NULL;
			}
			break;
		case '4':
			ScanShort("请输入患者提供的看病记录ID：", &tid, true);
			currCR = FindCRByID(tid);
			if (currCR == NULL) {
				printf("看病记录ID无效！询问患者提供的看病记录ID是否正确！\n");
				_pause();
				break;
			}
			currMR = FindMRByCR(currCR);
			if (currMR == NULL) {
				printf("该看病记录不含处方！\n");
				_pause();
				break;
			}
			if (currMR->payed == 0) {
				printf("该处方尚未付款，拒绝发药！\n");
				_pause();
				break;
			}
			if (currMR->payed == 2) {
				printf("该处方已经发药，拒绝重复发药！\n");
				_pause();
				break;
			}
			for (int i = 0; i < currMR->medCnt; i++) {
				currDrug = FindDrug(currMR->medList[i]);
				if (currDrug == NULL) {
					printf("找不到ID为%04d的药品！取消此次出库！\n", currMR->medList[i]);
					succStockOut = false;
					failPos = i;
					break;
				}
				if (stockOut(currDrug, currMR->medCntList[i])) {
					printf("%s（库存：%d）出库成功！\n", currDrug->name, currDrug->stock);
				}
				else {
					succStockOut = false;
					failPos = i;
					break;
				}
			}
			if (!succStockOut) {
				printf("出库失败！\n");
				//回滚
				for (int i = 0; i <= failPos; i++) {
					currDrug = FindDrug(currMR->medList[i]);
					if (currDrug == NULL) {
						continue;
					}
					currDrug->stock += currMR->medCntList[i];
				}
				break;
			}
			currMR->payed = 2;
			printf("已完成操作\n");
			_pause();
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)")) op = -52;
			break;
		default:
			break;
		}

		if (op == -52)
		{
			SaveDrugToFile();
			LoadDrugFromFile();
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}

}