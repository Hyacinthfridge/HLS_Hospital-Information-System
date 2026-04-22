#include "billSys.h"

Money createMoney(int yuan, int jiao, int fen) {
	return (long long)yuan * 100 + jiao * 10 + fen;
}

void PrintMoney(Money m) {
	if (m > MAX_MONEY) {
		printf("待打印的钱数太大！\n");
		return;
	}
	int yuan = m / 100;
	int jiao = (m / 10) % 10;
	int fen = m % 10;
	printf("%d.%02d元", yuan, jiao * 10 + fen);
}
void pay() {
	ScanOption("请选择付款方式：1.微信\t2.支付宝\t3.线下付款", '1', '3');
	printf("------------------\n");
	printf("|                |\n");
	printf("|                |\n");
	printf("|      这是      |\n");
	printf("|     付款码     |\n");
	printf("|                |\n");
	printf("|                |\n");
	printf("------------------\n");
	sleep(500);
	printf("注：此处假设患者已经扫码付款或在窗口付款\n");
}

bool payMR(Patient* pat) {
	if (pat == NULL)return false;
	Money total = 0;
	MR* AllMR[MAX_REC_CNT];
	MR* payMR[MAX_REC_CNT];
	int p = 0;
	Drug* currDrug;
	int mr_siz = FindMRByPat(pat->id, AllMR);
	if (mr_siz == 0) {
		printf("当前暂无待付款处方！\n");
		return false;
	}
	bool flag = false;
	for (int i = 0; i < mr_siz; i++) {
		if (AllMR[i]->payed != 0)continue;
		flag = true;
		printf("当前计算处方：\n");
		PrintMR(AllMR[i], true);
		for (int j = 0; j < AllMR[i]->medCnt; j++) {
			currDrug = FindDrug(AllMR[i]->medList[j]);
			if (currDrug == NULL) {
				printf("当前处方（ID：%04d）中有无效的药品，取消该项药费计算！\n", AllMR[i]->id);
				continue;
			}
			
			total += currDrug->price * AllMR[i]->medCntList[j];
		}
		payMR[p++] = AllMR[i];
	}
	if (!flag) {
		printf("当前暂无待付款处方！\n");
		return false;
	}
	printf("计算完成！您总共需要付款："); PrintMoney(total); printf("\n");
	pay();
	// 添加流水
	char desc[LONG_STR_LENGTH];
	sprintf(desc, "处方缴费，患者ID:%04d", pat->id);
	AddTransaction(TRANS_INCOME, SUB_PRESCRIPTION, total, desc);
	printf("付款成功！\n请到药房医生处拿药\n");
	currHospitalMoney += total;
	for (int i = 0; i < p; i++) {
		payMR[i]->payed = 1;
	}
	return true;
}

bool payRR(RR* rr) {
	if (rr == NULL) {
		printf("挂号记录不存在！\n");
		_pause();
		return false;
	}
	printf("医院挂号费："); PrintMoney(registerMoney); printf("\n");
	pay();
	char desc[LONG_STR_LENGTH];
	sprintf(desc, "挂号费，患者ID:%04d", rr->patId);
	AddTransaction(TRANS_INCOME, SUB_REGISTER, registerMoney, desc);
	currHospitalMoney += registerMoney;
	return true;
}

bool payAR(Patient* pat) {
	if (pat == NULL)return false;
	PRINT_DIV_THICK();
	printf("|    剩余住院费："); PrintMoney(pat->reminAR); printf("\n");
	PRINT_DIV_THICK();
	if (!ScanBoolean("是否续费？(y/n)\n")) { return false; }
	Money m = ScanMoney("请输入续费金额：");
	pay();

	char desc[LONG_STR_LENGTH];
	sprintf(desc, "住院续费，患者ID:%04d", pat->id);
	AddTransaction(TRANS_INCOME, SUB_ADMIT, m, desc);  // m为缴费金额

	printf("续费成功！\n");
	currHospitalMoney += m;
	pat->reminAR += m;
	return true;
}

bool payAR_auto(Patient* pat, Money m) {
	if (pat == NULL)return false;
	printf("应付住院费："); PrintMoney(m); printf("\n");
	pay();

	char desc[LONG_STR_LENGTH];
	sprintf(desc, "住院费，患者ID:%04d", pat->id);
	AddTransaction(TRANS_INCOME, SUB_ADMIT, m, desc);  // m为缴费金额

	printf("预付款成功！\n");
	currHospitalMoney += m;
	pat->reminAR += m;
	return true;
}

void menu_pay(Patient* pat) {
	clear();
	if (pat == NULL) {
		printf("当前用户不存在！退出中……\n");
		sleep(500);
		return;
	}
	char op;
	while (1) {
		if (pat->reminAR <= GWMoney && pat->wardID != -1) {
			printf("|   住院余额低，请尽快续费！\n");
		}
		PRINT_DIV_THICK();
		printf("|      缴费界面\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.药品缴费\n");
		printf("|   2.住院续费\n");
		printf("|   0.返回上一级\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '2');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		switch (op) {
		case '1':
			payMR(pat);
			_pause();
			break;
		case '2':
			payAR(pat);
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
			SaveRecordToFile();
			LoadRecordFromFile();
			sleep(500);
			clear();
			break;
		}
		sleep(500);
		clear();
	}
}

