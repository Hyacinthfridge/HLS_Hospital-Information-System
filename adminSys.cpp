#include "adminSys.h"

static void Save() {
	SaveDepToFile();
	SaveDocToFile();
	SavePatToFile();
	SaveDrugToFile();
	SaveWardToFile();
	SaveRecordToFile();
	SaveRegToFile();
	SaveConfig();
	SaveTransactionToFile();
}
static void Load() {
	LoadDepFromFile();
	LoadDocFromFile();
	LoadPatFromFile();
	LoadDrugFromFile();
	LoadWardFromFile();
	LoadRecordFromFile();
	LoadRegFromFile();
	LoadConfig();
	LoadTransactionFromFile();
}
//1
static void menu_dep_admin() {
	clear();
	short tid;
	char op;
	bool flag;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    医院科室信息管理系统\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.添加科室信息\n");
		printf("|   2.查询科室信息\n");
		printf("|   3.浏览全部\n");
		printf("|   4.修改科室信息\n");
		printf("|   5.删除科室信息\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '5');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			AddDep();
			break;
		case '2':
			ScanShort("请输入科室ID：", &tid, true);
			pDepTmp = FindDepByID(tid);
			if (pDepTmp == NULL) {
				printf("没找到该ID对应的科室\n");
			}
			else {
				PrintDepInfo(pDepTmp, true);
				pDepTmp = NULL;
			}
			_pause();
			break;
		case '3':
			PrintAllDepInfo();
			_pause();
			break;
		case '4':
			flag = false;
			do {
				ScanShort("请输入科室ID：", &tid, true);
				flag = ModifyDep(tid);
			} while (!flag && ScanBoolean("修改失败，是否重新修改？(y/n)"));
			printf("修改结束\n");
			break;
		case '5':
			flag = false;
			do {
				ScanShort("请输入科室ID：", &tid, true);
				DeleteDep(tid);
			} while (ScanBoolean("是否继续删除？(y/n)"));
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)")) op = -52;
			break;
		default:
			break;
		}

		if (op == -52)
		{
			SaveDocToFile();
			SaveDepToFile();
			LoadDocFromFile();
			LoadDepFromFile();
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}
}
//2
static void menu_doc_admin() {
	clear();
	short tid;
	char op;
	bool flag;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    医生信息管理系统\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.添加医生信息\n");
		printf("|   2.查找医生信息\n");
		printf("|   3.列出所有\n");
		printf("|   4.修改医生信息\n");
		printf("|   5.删除医生信息\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择进入：", '0', '5');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			AddDoc();
			break;
		case '2':
			//flush_data();
			ScanShort("请输入医生ID：", &tid, true);
			pDocTmp = FindDocByID(tid);
			if (pDocTmp == NULL) {
				printf("没有找到该ID对应的医生！\n");
			}
			else {
				PrintDocInfo(pDocTmp, true);
				pDocTmp = NULL;
			}
			_pause();
			break;
		case '3':
			PrintAllDocInfo();
			_pause();
			break;
		case '4':
			flag = false;
			do {
				ScanShort("请输入医生ID：", &tid, true);
				flag = ModifyDoc(tid);
			} while (!flag && ScanBoolean("修改失败，是否继续修改？(y/n)："));
			printf("修改结束\n");
			break;
		case '5':
			flag = false;
			do {
				ScanShort("请输入医生ID：", &tid, true);
				DeleteDoc(tid);
			} while (ScanBoolean("是否继续删除？(y/n)"));
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)：")) op = -52;
			break;
		default:
			break;
		}

		if (op == -52)
		{
			SaveDocToFile();
			LoadDocFromFile();
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}
}
//3
static void menu_drug_admin() {
	clear();
	short tid;
	char op;
	bool flag;
	short cnt;
	int warn;
	while (1) {
		drugLowWarning();
		PRINT_DIV_THICK();
		printf("|    医院药品信息管理系统\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.添加药品信息\n");
		printf("|   2.查询药品信息\n");
		printf("|   3.浏览全部\n");
		printf("|   4.修改药品信息\n");
		printf("|   5.删除药品信息\n");
		printf("|   6.人工入库\n");
		printf("|   7.人工出库\n");
		printf("|   8.设置药品告警阈值\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '8');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			AddDrug();
			break;
		case '2':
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
		case '3':
			PrintAllDrugInfo();
			_pause();
			break;
		case '4':
			flag = false;
			do {
				ScanShort("请输入药品ID：", &tid, true);
				flag = ModifyDrug(tid);
			} while (!flag && ScanBoolean("修改失败，是否重新修改？(y/n)"));
			printf("修改结束\n");
			break;
		case '5':
			flag = false;
			do {
				ScanShort("请输入药品ID：", &tid, true);
				DeleteDrug(tid);
			} while (ScanBoolean("是否继续删除？(y/n)"));
			break;
		case '6':
			ScanShort("请输入药品ID：", &tid, true);
			pDrugTmp = FindDrug(tid);
			if (pDrugTmp == NULL) {
				printf("没找到该ID对应的药品\n");
			}
			else {
				printf("%s（库存：%d）\n", pDrugTmp->name, pDrugTmp->stock);
				ScanShort("请输入入库数量（1~9999）", &cnt, false);
				if (stockIn(pDrugTmp, cnt)) {
					printf("人工入库成功！\n");
					printf("%s（库存：%d）\n", pDrugTmp->name, pDrugTmp->stock);
					_pause();
				}
				else {
					printf("人工入库失败！\n此次修改将被撤销\n");
					_pause();
				}
				pDrugTmp = NULL;
			}
			break;
		case '7':
			ScanShort("请输入药品ID：", &tid, true);
			pDrugTmp = FindDrug(tid);
			if (pDrugTmp == NULL) {
				printf("没找到该ID对应的药品\n");
			}
			else {
				printf("%s（库存：%d）\n", pDrugTmp->name, pDrugTmp->stock);
				ScanShort("请输入出库数量（1~9999）", &cnt, false);
				if (stockOut(pDrugTmp, cnt)) {
					printf("人工出库成功！\n");
					printf("%s（库存：%d）\n", pDrugTmp->name, pDrugTmp->stock);
					_pause();
				}
				else {
					printf("人工出库失败！\n此次修改将被撤销\n");
					_pause();
				}
				pDrugTmp = NULL;
			}
			break;
		case '8':
			printf("当前药品告警阈值：%d", LOWEST_MEDICINE_CNT);
			do{
				ScanInt("请输入新的药品告警阈值：", &warn);
			} while (warn <= 0 && printf("药品告警阈值不得小于1！\n"));
			LOWEST_MEDICINE_CNT = warn;
			printf("修改完成\n");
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
//4
static void AddPat_admin() {
	short pId;
	char name[NAME_LENGTH];
	int gender;
	char teleNumber[SHORT_STR_LENGTH];
	char homeAddress[LONG_STR_LENGTH];
	char pmh[LONG_STR_LENGTH];
	char pass[SHORT_STR_LENGTH];

	do {
		ScanShort("请输入患者ID：", &pId, false);
		ScanText("请输入患者姓名：", name, NAME_LENGTH);
		gender = ScanOption("请选择患者性别：1.男\t2.女\t", '1', '2') - '0';
		ScanText("请输入患者联系电话(若没有可填无)：", teleNumber, SHORT_STR_LENGTH);
		ScanText("请输入患者家庭住址(若没有可填无)：", homeAddress, LONG_STR_LENGTH);
		ScanText("请输入患者既往病史(若没有可填无)：", pmh, LONG_STR_LENGTH);
		ScanText("请设置患者密码：", pass, SHORT_STR_LENGTH);
		AddPat(pId, name, gender, teleNumber, homeAddress, pmh, pass);
	} while (ScanBoolean("是否继续添加患者？(y/n)"));
}
static void menu_pat_admin() {
	clear();
	short tid;
	char op;
	bool flag;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    医院患者信息管理系统\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.添加患者信息\n");
		printf("|   2.查询患者信息\n");
		printf("|   3.浏览全部\n");
		printf("|   4.修改患者信息\n");
		printf("|   5.删除患者信息\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '5');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			AddPat_admin();
			break;
		case '2':
			if (ScanBoolean("是否使用模糊查找？(y/n)")) {
				char fuzz[SHORT_STR_LENGTH];
				Patient* result[MAX_PAT_CNT];
				ScanText("请输入患者姓名关键词：", fuzz, SHORT_STR_LENGTH);
				int found = FindPatByNameFuzzy(fuzz, result);
				if (found == 0) {
					printf("未找到姓名包含“%s”的患者。\n",fuzz);
				}
				else {
					printf("找到 %d 位患者：\n", found);
					for (int i = 0; i < found; i++) {
						PrintPatInfo(result[i], false);
					}
				}
			}
			else {
				ScanShort("请输入患者ID：", &tid, true);
				pPatTmp = FindPat(tid);
				if (pPatTmp == NULL) {
					printf("没找到该ID对应的患者\n");
				}
				else {
					PrintPatInfo(pPatTmp, true);
					pPatTmp = NULL;
				}
			}
			_pause();
			break;
		case '3':
			PrintAllPatInfo();
			_pause();
			break;
		case '4':
			flag = false;
			do {
				ScanShort("请输入患者ID：", &tid, true);
				flag = ModifyPat(tid);
			} while (!flag && ScanBoolean("修改失败，是否重新修改？(y/n)"));
			printf("修改结束\n");
			break;
		case '5':
			flag = false;
			do {
				ScanShort("请输入患者ID：", &tid, true);
				DeletePat(tid);
			} while (ScanBoolean("是否继续删除？(y/n)"));
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)")) op = -52;
			break;
		default:
			break;
		}

		if (op == -52)
		{
			SavePatToFile();
			LoadPatFromFile();
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}
}
//5
static bool AdmitPat_admin(short Wid) {
	bool admit = false;
	int daysOfAdmit = -1;
	short pid;
	time_t recTim;
	AR* rec = NULL;
	pWardTmp = FindWard(Wid);
	if (pWardTmp == NULL) {
		printf("没找到该ID对应的病房\n");
		printf("正在退出……\n");
		sleep(500);
		return false;
	}
	ScanShort("请输入病人ID：", &pid, false);
	do {
		ScanInt("请输入拟住院天数：", &daysOfAdmit);
	} while (daysOfAdmit < 0 && printf("输入不合法！请重新输入，拟住院天数必须大于等于0\n"));
	if (ScanBoolean("是否手动输入入院记录时间？(y/n) ")) {
		recTim = ScanTime("请输入入院记录时间\t");
	}
	else {
		recTim = getCurrTime();
	}
	rec = AdmitPat(Wid, -1, pid, daysOfAdmit, -1, recTim);
	if (rec == NULL) {
		printf("人工办理入院失败！\n");
		_pause();
		return false;
	}
	if (ScanBoolean("是否查看入院记录？(y/n)")) {
		PrintAR(rec, true);
	}
	_pause();
	return true;
}
static bool DischargePat_admin(int Pid, bool manual) {
	DR* rec = NULL;
	time_t recTim;
	if (ScanBoolean("是否手动输入出院记录时间？(y/n) "))
	{
		recTim = ScanTime("请输入出院记录时间\t");
	}
	else {
		recTim = getCurrTime();
	}
	printf("注：人工办理出院时系统不负责收费，请手动向患者收费！\n");
	rec = DischargePat(-1, Pid, recTim, recTim, false);
	if (rec == NULL) {
		printf("人工办理出院失败！\n");
		_pause();
		return false;
	}
	if (ScanBoolean("是否查看出院记录？(y/n)")) {
		PrintDR(rec, true);
	}
	_pause();
	return true;
}
static void menu_ward_admin() {
	clear();
	short tid;
	char op;
	bool flag;
	while (1) {
		autoDischargeAllPat();
		PRINT_DIV_THICK();
		printf("|    医院病房信息管理系统\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.添加病房信息\n");
		printf("|   2.查询病房信息\n");
		printf("|   3.浏览全部\n");
		printf("|   4.修改病房信息\n");
		printf("|   5.删除病房信息\n");
		printf("|   6.人工办理患者入院\n");
		printf("|   7.人工办理患者出院\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '7');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			AddWard();
			break;
		case '2':
			ScanShort("请输入病房ID：", &tid, true);
			pWardTmp = FindWard(tid);
			if (pWardTmp == NULL) {
				printf("没找到该ID对应的病房\n");
			}
			else {
				PrintWardInfo(pWardTmp, true, true);
				pWardTmp = NULL;
			}
			_pause();
			break;
		case '3':
			PrintAllWardInfo();
			_pause();
			break;
		case '4':
			flag = false;
			do {
				ScanShort("请输入病房ID：", &tid, true);
				flag = ModifyWard(tid);
			} while (!flag && ScanBoolean("修改失败，是否重新修改？(y/n)"));
			printf("修改结束\n");
			break;
		case '5':
			flag = false;
			do {
				ScanShort("请输入病房ID：", &tid, true);
				DeleteWard(tid);
			} while (ScanBoolean("是否继续删除？(y/n)"));
			break;
		case '6':
			flag = false;
			do {
				ScanShort("请输入病房ID：", &tid, true);
				flag = AdmitPat_admin(tid);
			} while (!flag && ScanBoolean("办理入院失败，是否重新办理入院？(y/n)"));
			break;
		case '7':
			flag = false;
			do {
				ScanShort("请输入病人ID：", &tid, true);
				flag = DischargePat_admin(tid, true);
			} while (!flag && ScanBoolean("办理出院失败，是否重新办理出院？(y/n)"));
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)")) op = -52;
			break;
		default:
			break;
		}

		if (op == -52)
		{
			SaveWardToFile();
			SavePatToFile();
			LoadWardFromFile();
			LoadPatFromFile();
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}
}
//6
static void menu_money_admin() {
	clear();
	char op;
	while(1){
		PRINT_DIV_THICK();
		printf("|    当前医院运营资金："); PrintMoney(currHospitalMoney); printf("\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.修改挂号费\n");
		printf("|   2.修改普通病房住院费\n");
		printf("|   3.修改隔离病房住院费\n");
		printf("|   4.修改ICU住院费\n");
		printf("|   0.返回上一级\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择进入：", '0', '4');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		switch (op) {
		case '1':
			printf("当前挂号费："); PrintMoney(registerMoney); printf("\n");
			registerMoney = ScanMoney("请输入新挂号费：");
			printf("当前挂号费："); PrintMoney(registerMoney); printf("\n");
			break;
		case '2':
			printf("当前普通病房住院费："); PrintMoney(GWMoney); printf("\n");
			GWMoney = ScanMoney("请输入新普通病房住院费：");
			printf("当前普通病房住院费："); PrintMoney(GWMoney); printf("\n");
			break;
		case '3':
			printf("当前隔离病房住院费："); PrintMoney(IWMoney); printf("\n");
			IWMoney = ScanMoney("请输入新隔离病房住院费：");
			printf("当前隔离病房住院费："); PrintMoney(IWMoney); printf("\n");
			break;
		case '4':
			printf("当前ICU住院费："); PrintMoney(ICUMoney); printf("\n");
			ICUMoney = ScanMoney("请输入新ICU住院费：");
			printf("当前ICU住院费："); PrintMoney(ICUMoney); printf("\n");
			break;
		case '0':
			if (ScanBoolean("确定返回上一级吗？(y/n)"))return;
			break;
		}
		_pause();
		clear();
	}
}
//7
static void menu_pass_admin() {
	clear();
	char op;
	short tmp;
	while(1){
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.修改管理员密钥\n");
		printf("|   2.修改药房医生密钥\n");
		printf("|   0.返回上一级\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择进入：", '0', '2');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		switch (op) {
		case '1':
		{
			char oldPass[SHORT_STR_LENGTH], newPass[SHORT_STR_LENGTH];
			ScanText("请输入当前管理员密钥：", oldPass, SHORT_STR_LENGTH);
			if (strcmp(oldPass, ADMIN_PASS) != 0) {
				printf("密钥错误！拒绝修改\n");
				break;
			}
			ScanText("请输入新的管理员密钥：", newPass, SHORT_STR_LENGTH);
			strcpy(ADMIN_PASS, newPass);
			printf("修改成功！\n");
		}
		break;
		case '2':
		{
			char oldPass[SHORT_STR_LENGTH], newPass[SHORT_STR_LENGTH];
			ScanText("请输入当前药房医生密钥：", oldPass, SHORT_STR_LENGTH);
			if (strcmp(oldPass, DRUG_PASS) != 0) {
				printf("密钥错误！拒绝修改\n");
				break;
			}
			ScanText("请输入新的药房医生密钥：", newPass, SHORT_STR_LENGTH);
			strcpy(DRUG_PASS, newPass);
			printf("修改成功！\n");
		}
		break;
		case '0':
			if (ScanBoolean("确定返回上一级吗？(y/n)"))return;
			break;
		}
		_pause();
		clear();
	}
}
//8
static void menu_report_admin() {
	clear();
	char op;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    报表统计中心\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.财务流水报表（可按时间段）\n");
		printf("|   2.病房床位使用状况\n");
		printf("|   3.医生繁忙程度\n");
		printf("|   4.药品销量统计\n");
		printf("|   0.返回上级\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '4');
		if (op != '0') if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }

		switch (op) {
		case '1': {
			int year, month, day, hour, minute;
			struct tm tm_start = { 0 }, tm_end = { 0 };
			time_t start, end;
			int scanf_result;

			// ---------- 输入起始日期和时间 ----------
			printf("\n请输入统计起始日期和时间：\n");
			do {
				printf("起始日期 (格式: 年-月-日，例如 2024-12-31): ");
				scanf_result = scanf("%d-%d-%d", &year, &month, &day);
				flush();
				if (scanf_result != 3) {
					printf("格式错误！请按 YYYY-MM-DD 输入。\n");
					continue;
				}
				if (month < 1 || month > 12) {
					printf("月份必须在 1-12 之间。\n");
					continue;
				}
				if (day < 1 || day > 31) {
					printf("日期必须在 1-31 之间。\n");
					continue;
				}
				break;
			} while (1);

			printf("起始时间 (格式: 时:分，例如 14:30): ");
			scanf_result = scanf("%d:%d", &hour, &minute);
			flush();
			if (scanf_result != 2 || hour < 0 || hour > 23 || minute < 0 || minute > 59) {
				printf("时间格式错误，将使用默认时间 00:00。\n");
				hour = 0; minute = 0;
			}

			tm_start.tm_year = year - 1900;
			tm_start.tm_mon = month - 1;
			tm_start.tm_mday = day;
			tm_start.tm_hour = hour;
			tm_start.tm_min = minute;
			tm_start.tm_sec = 0;
			tm_start.tm_isdst = -1;
			start = mktime(&tm_start);
			if (start == -1) {
				printf("起始日期时间无效，请重新选择。\n");
				_pause();
				break;
			}

			// ---------- 输入结束日期和时间 ----------
			printf("\n请输入统计结束日期和时间：\n");
			do {
				printf("结束日期 (格式: 年-月-日，例如 2025-01-15): ");
				scanf_result = scanf("%d-%d-%d", &year, &month, &day);
				flush();
				if (scanf_result != 3) {
					printf("格式错误！请按 YYYY-MM-DD 输入。\n");
					continue;
				}
				if (month < 1 || month > 12) {
					printf("月份必须在 1-12 之间。\n");
					continue;
				}
				if (day < 1 || day > 31) {
					printf("日期必须在 1-31 之间。\n");
					continue;
				}
				break;
			} while (1);

			printf("结束时间 (格式: 时:分，例如 23:59): ");
			scanf_result = scanf("%d:%d", &hour, &minute);
			flush();
			if (scanf_result != 2 || hour < 0 || hour > 23 || minute < 0 || minute > 59) {
				printf("时间格式错误，将使用默认时间 23:59。\n");
				hour = 23; minute = 59;
			}

			tm_end.tm_year = year - 1900;
			tm_end.tm_mon = month - 1;
			tm_end.tm_mday = day;
			tm_end.tm_hour = hour;
			tm_end.tm_min = minute;
			tm_end.tm_sec = 59;
			tm_end.tm_isdst = -1;
			end = mktime(&tm_end);
			if (end == -1) {
				printf("结束日期时间无效，请重新选择。\n");
				_pause();
				break;
			}

			// ---------- 校验时间顺序 ----------
			if (difftime(end, start) < 0) {
				printf("错误：结束时间不能早于起始时间！\n");
				_pause();
				break;
			}

			// 调用报表函数
			PrintFinancialReport(start, end);
			_pause();
			break;
		}
		case '2':
			PrintWardUsageReport();
			_pause();
			break;
		case '3':
			PrintDoctorBusyReport();
			_pause();
			break;
		case '4':
			PrintMedicineSalesReport();
			_pause();
			break;
		case '0':
			if (ScanBoolean("确定返回上级吗？(y/n)")) return;
			break;
		}
		clear();
	}
}
void menu_admin() {
	char pass[SHORT_STR_LENGTH];
	ScanText("请输入管理员密钥：", pass, SHORT_STR_LENGTH);
	if (strcmp(pass, ADMIN_PASS) != 0) {
		printf("密钥错误！\n");
		sleep(500);
		return;
	}
	printf("密钥正确！\n");
	sleep(500);
	clear();
	char op;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    欢迎您 管理员\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.科室菜单\n");
		printf("|   2.医生菜单\n");
		printf("|   3.药品菜单\n");
		printf("|   4.病人菜单\n");
		printf("|   5.病房菜单\n");
		printf("|   6.资金管理\n");
		printf("|   7.密钥管理\n");
		printf("|   8.打印数据统计报表\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择进入：", '0', '8');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			menu_dep_admin();
			break;
		case '2':
			menu_doc_admin();
			break;
		case '3':
			menu_drug_admin();
			break;
		case '4':
			menu_pat_admin();
			break;
		case '5':
			menu_ward_admin();
			break;
		case '6':
			menu_money_admin();
			break;
		case '7':
			menu_pass_admin();
			break;
		case '8':
			menu_report_admin();
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)：")) op = -52;
			break;
		default:
			break;
		}

		if (op == -52)
		{
			Save();
			Load();
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}
}