#include "patientSys.h"


static short getValidID() {
	int ret = -1;
	int cnt = 0;
	for (short i = 1; i <= 9999; i++) {
		if (FindPat(i) == NULL) {
			if (ret == -1)ret = i;
		}
		else {
			cnt++;
		}
	}
	if (cnt > MAX_PAT_CNT)return -1;
	return ret;
}

static void menu_pat_reg() {
	short pId;
	char name[NAME_LENGTH];
	int gender;
	char teleNumber[SHORT_STR_LENGTH];
	char homeAddress[LONG_STR_LENGTH];
	char pmh[LONG_STR_LENGTH];
	char pass[SHORT_STR_LENGTH];
	clear();

	pId = getValidID();
	if (pId == -1) {
		printf("该医院已无法收治更多病人！如有疑问，请联系管理员！\n");
		return;
	}
	ScanText("请输入您的姓名：", name, NAME_LENGTH - 1);
	Patient* pats[300];
	int pats_siz = FindAllPatByName(name, pats);
	if (pats_siz > 0) {
		printf("检测到同名患者，为避免重复注册，请先查看下列患者信息，确认您的确未注册过再选择继续注册！\n");
		for (int i = 0; i < pats_siz; i++) {
			PrintPatInfo(pats[i], false);
		}
		if (!ScanBoolean("是否继续注册？(y/n)")) {
			return;
		}
	}
	gender = ScanOption("请选择您的性别：1.男\t2.女\t", '1', '2') - '0';
	ScanText("请输入您的联系电话(可填无)：", teleNumber, SHORT_STR_LENGTH);
	ScanText("请输入您的家庭住址(可填无)：", homeAddress, LONG_STR_LENGTH);
	ScanText("请输入您的既往病史(可填无)：", pmh, LONG_STR_LENGTH);
	ScanText("请输入您的密码：", pass, SHORT_STR_LENGTH);
	Patient* curr;
	if ((curr = AddPat(pId, name, gender, teleNumber, homeAddress, pmh, pass)) == NULL) {
		printf("注册失败！\n");
		_pause();
		return;
	}
	
	printf("注册成功！\n");
	PrintPatInfo(curr, true);
	printf("以上是您的注册信息\n");
	printf("您的ID是%04d，您的ID是登录时的唯一凭证，请妥善保存！\n", curr->id);

	_pause();

}

static void menu_pat_login() {
	short pid;
	char pass[SHORT_STR_LENGTH];
	ScanShort("请输入您的ID：", &pid, false);
	Patient* pPatCurr = FindPat(pid);
	if (pPatCurr == NULL) {
		printf("该ID不存在，登录失败！\n");
		printf("如果您是第一次使用本系统，请先注册！\n");
		printf("如果您忘记了自己的ID，请联系管理员处理！\n");
		_pause();
		return;
	}
	ScanText("请输入您的密码：", pass, SHORT_STR_LENGTH);
	if (strcmp(pass, pPatCurr->password) != 0) {
		printf("密码错误！\n");
		printf("如果您忘记了自己的密码，请联系管理员处理！\n");
		_pause();
		return;
	}
	printf("登录成功！\n");
	sleep(500);
	clear();
	short tid;
	char op;
	RR* RRret[MAX_REC_CNT];
	CR* CRret[MAX_REC_CNT];
	ER* ERret[MAX_REC_CNT];
	AR* ARret[MAX_REC_CNT];
	DR* DRret[MAX_REC_CNT];
	MR* MRret[MAX_REC_CNT];
	char oldPass[SHORT_STR_LENGTH];
	int tsiz = 0;
	while (1) {
		autoDischargePat(pid);
		PRINT_DIV_THICK();
		printf("|    欢迎您 %s %s\n", pPatCurr->name, pPatCurr->gender == 2 ? "女士" : "先生");
		PRINT_DIV_THICK();
		// 查找当前活跃的挂号记录
		RR* activeReg = FindActiveRRByPat(pPatCurr->id);
		if (activeReg != NULL) {
			PRINT_DIV_THICK();
			printf("|    您当前活跃的挂号记录：\n");
			PrintRR(activeReg, false);
			PRINT_DIV_THICK();
			printf("|    请及时就诊，以免过期。\n");
			PRINT_DIV_THICK();
		}
		else {
			PRINT_DIV_THICK();
			printf("|    您当前没有活跃的挂号记录。\n");
			PRINT_DIV_THICK();
		}
		printf("|\n");
		printf("|   1.挂号\n");
		printf("|   2.查询个人就诊历史\n");
		printf("|   3.缴费\n");
		printf("|   4.查看我的药品\n");
		printf("|   5.查看并修改个人信息\n");
		printf("|   6.修改密码\n");
		printf("|   0.退出登录\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '6');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		char searchOp;

		switch (op)
		{
		case '1':
			Register_pat(pPatCurr->id);
			break;
		case '2':
			searchOp = ScanOption("请输入记录类型：\n1.挂号记录\n2.看病记录\n3.检查记录\n4.住院记录\n", '1', '4');
			switch (searchOp) {
			case '1':
				PRINT_DIV_THICK();
				printf("|   挂号记录\n");
				tsiz = FindRRByPat(pPatCurr->id, RRret);
				if (tsiz == 0)printf("|   无\n");
				for (int i = 0; i < tsiz; i++) {
					PrintRR(RRret[i], false);
				}
				PRINT_DIV_THICK();
				break;
			case '2':
				PRINT_DIV_THICK();
				printf("|   看病记录\n");
				tsiz = FindCRByPat(pPatCurr->id, CRret);
				if (tsiz == 0)printf("|   无\n");
				for (int i = 0; i < tsiz; i++) {
					PrintCR(CRret[i], false);
				}
				PRINT_DIV_THICK();
				break;
			case '3':
				PRINT_DIV_THICK();
				printf("|   检查记录\n");
				tsiz = FindERByPat(pPatCurr->id, ERret);
				if (tsiz == 0)printf("|   无\n");
				for (int i = 0; i < tsiz; i++) {
					PrintER(ERret[i], false);
				}
				PRINT_DIV_THICK();
				break;
			case '4':
				PRINT_DIV_THICK();
				printf("|   入院记录\n");
				tsiz = FindARByPat(pPatCurr->id, ARret);
				if (tsiz == 0)printf("|   无\n");
				for (int i = 0; i < tsiz; i++) {
					PrintAR(ARret[i], false);
				}
				PRINT_DIV();
				printf("|   出院记录\n");
				tsiz = FindDRByPat(pPatCurr->id, DRret);
				if (tsiz == 0)printf("|   无\n");
				for (int i = 0; i < tsiz; i++) {
					PrintDR(DRret[i], false);
				}
				PRINT_DIV_THICK();
				break;
			default:
				break;
			}
			_pause();
			break;
		case '3':
			menu_pay(pPatCurr);
			break;
		case '4':
			patViewPrescription(pPatCurr);
			break;
		case '5':
			PrintPatInfo(pPatCurr, true);
			if (ScanBoolean("需要修改吗？(y/n)")) {
				ModifyPat_pat(pPatCurr->id);
			}
			break;
		case '6':
			ScanText("请输入旧的密码：", oldPass, SHORT_STR_LENGTH);
			if (strcmp(oldPass, pPatCurr->password)) {
				printf("密码错误，拒绝修改！\n");
				break;
			}
			ScanText("新密码：", pPatCurr->password, SHORT_STR_LENGTH);
			printf("修改成功！\n");
			_pause(100);
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)")) op = -52;
			break;
		default:
			break;
		}

		if (op == -52)
		{
			printf("正在退出……\n");
			pPatCurr = NULL;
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



void menu_pat() {
	clear();
	char op;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    欢迎使用患者系统\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.患者注册\n");
		printf("|   2.患者登录\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '2');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			menu_pat_reg();
			break;
		case '2':
			menu_pat_login();
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)")) op = -52;
			break;
		default:
			break;
		}

		if (op == -52)
		{
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}
}