#include "adminSys.h"
#include "imp.h"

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
int main() {
	Load();
	clear();
	SetCurrentDate();

	// 询问是否从TXT导入基础数据（科室、医生、患者、药品、病房）
	if (ScanBoolean("是否从TXT文件导入基础数据（科室/医生/患者/药品/病房）？（注意：重新导入会清空当前所有数据！）(y/n)")) {
		// 1. 导入数据（会清空并重建基础链表）
		ImportBaseDataFromTXT();
		//// 2. 将导入的基础数据保存到文件
		SaveDepToFile();
		SaveDocToFile();
		SavePatToFile();
		SaveDrugToFile();
		SaveWardToFile();
	}
	//刷新
	Load();

	clear();
	char op;
	while (1) {
		PRINT_DIV_THICK();
		printf("|    医疗管理系统 ver 1.0.0\n");
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.管理员入口\n");
		printf("|   2.患者入口\n");
		printf("|   3.医生入口\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择进入：", '0', '3');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			menu_admin();
			break;
		case '2':
			menu_pat();
			break;
		case '3':
			menu_doc();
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
	return 0;
}