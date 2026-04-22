#include "doctorSys.h"


static void menu_doc_login() {
	short did;
	char pass[SHORT_STR_LENGTH];
	ScanShort("请输入您的ID：", &did, false);
	Doctor* pDocCurr = FindDocByID(did);
	if (pDocCurr == NULL) {
		printf("该ID不存在，登录失败！\n");
		printf("如果您是第一次使用本系统，请联系管理员获得自己的ID！\n");
		printf("如果您忘记了自己的ID，请联系管理员处理！\n");
		_pause();
		return;
	}
	ScanText("请输入您的密码：", pass, SHORT_STR_LENGTH);
	if (strcmp(pass, pDocCurr->password) != 0) {
		printf("密码错误！\n");
		printf("如果您是第一次使用本系统，请联系管理员获得默认密码！\n");
		printf("如果您忘记了自己的密码，请联系管理员处理！\n");
		_pause();
		return;
	}
	printf("登录成功！\n");
	sleep(500);
	clear();
	short tid;
	char op;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    欢迎您 %s %s\n", pDocCurr->duty, pDocCurr->name);
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.查看挂号病人\n");
		printf("|   2.查看个人信息\n");
		printf("|   3.修改密码\n");
		printf("|   0.退出登录\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '3');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			Register_doc(pDocCurr->id);
			break;
		case '2':
			PrintDocInfo(pDocCurr, true);
			_pause();
			break;
		case '3':
			ScanText("请输入新的密码：", pDocCurr->password, SHORT_STR_LENGTH);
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
			pDocCurr = NULL;
			SaveDocToFile();
			SaveRecordToFile();
			LoadDocFromFile();
			LoadRecordFromFile();
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}
}
void menu_doc() {
	clear();
	char op;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    欢迎使用医生系统\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.医生登录\n");
		printf("|   2.药房医生入口\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '2');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			menu_doc_login();
			break;
		case '2':
			menu_drug();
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