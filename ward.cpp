#include "ward.h"
Ward* pWardFront = NULL;
Ward* pWardRear = NULL;
Ward* pWardTmp = NULL;
// ward.cpp
const char* fWard = "ward.txt";

void LoadWardFromFile() {
	// 清空现有链表
	while (pWardFront != NULL) {
		pWardTmp = pWardFront;
		pWardFront = pWardFront->next;
		_free(pWardTmp, Ward);
	}
	pWardRear = NULL;
	pWardTmp = NULL;

	// 创建头节点
	_alloc(pWardFront, Ward);
	memset(pWardFront, 0, sizeof(Ward));
	pWardFront->id = -1;
	pWardRear = pWardFront;

	FILE* f = fopen(fWard, "r");
	if (f == NULL) {
		printf("病房文本文件 %s 不存在，将使用空列表。\n", fWard);
		return;
	}

	char line[1024];
	int lineNum = 0;
	while (fgets(line, sizeof(line), f)) {
		lineNum++;
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(pWardTmp, Ward);
		memset(pWardTmp, 0, sizeof(Ward));

		// 解析基本字段
		int fields = sscanf(line, "%hd\t%d\t%hd\t%d\t%d",
			&pWardTmp->id,
			&pWardTmp->type,
			&pWardTmp->departmentID,
			&pWardTmp->totalBedCount,
			&pWardTmp->currentPatientCount);

		if (fields != 5) {
			printf("警告：病房文件第 %d 行格式错误（解析到 %d 个字段），跳过。\n", lineNum, fields);
			_free(pWardTmp, Ward);
			continue;
		}

		// 查找制表符后的床位数组部分
		char* bedsStart = line;
		for (int i = 0; i < 5; i++) {
			bedsStart = strchr(bedsStart, '\t');
			if (!bedsStart) break;
			bedsStart++;
		}
		if (bedsStart) {
			// 按逗号解析数组
			char* token = strtok(bedsStart, ",");
			for (int i = 0; i < MAX_BED_CNT && token; i++) {
				pWardTmp->beds[i] = (short)atoi(token);
				token = strtok(NULL, ",");
			}
		}

		pWardTmp->next = NULL;
		pWardRear->next = pWardTmp;
		pWardRear = pWardTmp;
	}
	fclose(f);
	pWardTmp = NULL;
}

bool SaveWardToFile() {
	FILE* f = fopen(fWard, "w");
	if (f == NULL) {
		printf("无法创建病房文本文件 %s，放弃保存。\n", fWard);
		return false;
	}

	Ward* cur = pWardFront->next;  // 跳过头节点
	int count = 0;
	while (cur != NULL) {
		fprintf(f, "%hd\t%d\t%hd\t%d\t%d",
			cur->id,
			cur->type,
			cur->departmentID,
			cur->totalBedCount,
			cur->currentPatientCount);
		// 输出床位数组
		for (int i = 0; i < MAX_BED_CNT; i++) {
			fprintf(f, "%s%hd", (i == 0 ? "\t" : ","), cur->beds[i]);
		}
		fprintf(f, "\n");
		cur = cur->next;
		count++;
	}

	fclose(f);
	return true;
}

void AddWard() {
	do {
		_alloc(pWardTmp, Ward);

		ScanShort("请输入病房ID：", &pWardTmp->id, false);
		if (FindWard(pWardTmp->id) != NULL) {
			printf("病房编号%04d已存在\n", pWardTmp->id);
			_free(pWardTmp, Ward);
			pWardTmp = NULL;
			continue;
		}
		do {
			pWardTmp->type = ScanOption("请输入病房类型（0-普通病房 1-ICU 2-隔离病房）：", '0', '2') - '0';
		} while ((pWardTmp->type < 0 || pWardTmp->type >2) && printf("病房类型不合法！请重新输入！\n"));
		pWardTmp->departmentID = ScanDepartment("请选择科室录入方式", false);
		//床位默认初始化为空闲
		for (int i = 0; i < MAX_BED_CNT; i++) {
			pWardTmp->beds[i] = -1;
		}
		pWardTmp->totalBedCount = MAX_BED_CNT;
		pWardTmp->currentPatientCount = 0;
		pWardRear->next = pWardTmp;
		pWardRear = pWardRear->next;
		pWardTmp = NULL;
	} while (ScanBoolean("是否继续添加病房？(y/n)"));
}

void PrintWardInfo(Ward* ward, bool PrintDetail, bool divStyleThick) {
	if (divStyleThick)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   ID：%04d\n", ward->id);
	const char* typeStr;
	switch (ward->type) {
	case GW: typeStr = "普通病房"; break;
	case ICU: typeStr = "ICU"; break;
	case IW: typeStr = "隔离病房"; break;
	default: typeStr = "未知类型"; break;
	}
	printf("|   病房类型：%s\n", typeStr);
	Department* depTmp = NULL;
	depTmp = FindDepByID(ward->departmentID);
	printf("|   所属科室：%s\n", depTmp == NULL ? "无所属科室" : depTmp->name);
	if(PrintDetail){
		Patient* pat0, * pat1, * pat2;
		pat0 = FindPat(ward->beds[0]);
		pat1 = FindPat(ward->beds[1]);
		pat2 = FindPat(ward->beds[2]);
		printf("|   床位1：%s\n", pat0 == NULL ? "空闲" : pat0->name);
		printf("|   床位2：%s\n", pat1 == NULL ? "空闲" : pat1->name);
		printf("|   床位3：%s\n", pat2 == NULL ? "空闲" : pat2->name);
	}
	if (divStyleThick)PRINT_DIV_THICK();
	else PRINT_DIV();
}

void PrintAllWardInfo() {
	PRINT_DIV_THICK();
	printf("|                医院病房信息                |\n");
	pWardTmp = pWardFront->next;
	while (pWardTmp != NULL)
	{
		PrintWardInfo(pWardTmp, true, false);
		pWardTmp = pWardTmp->next;
	}
	PRINT_DIV_THICK();
	pWardTmp = NULL;
}

Ward* FindWard(short Wid) {
	Ward* tmp;
	tmp = pWardFront->next;
	while (tmp != NULL && tmp->id != Wid) {
		tmp = tmp->next;
	}
	return tmp;
}

int FindAllWardByDepartment(Department* dep, Ward** ret) {
	Ward* tmp;
	tmp = pWardFront->next;
	int p = 0;
	while (tmp != NULL) {
		if (tmp->departmentID == dep->id) {
			ret[p++] = tmp;
		}
		tmp = tmp->next;
	}
	return p;
}

bool ModifyWard(short Wid) {
	pWardTmp = FindWard(Wid);
	if (pWardTmp == NULL) {
		printf("没找到该ID对应的病房\n");
		return false;
	}
	char op;
	PRINT_DIV_THICK();
	printf("当前信息\n");
	PrintWardInfo(pWardTmp, false, true);
	do {
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.修改病房类型\n");
		printf("|   2.修改病房所属部门\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择修改项：", '1', '2');
		printf("\n");
		switch (op)
		{
		case '1':
			do {
				pWardTmp->type = ScanOption("请输入病房类型（0-普通病房 1-ICU 2-隔离病房）：", '0', '2') - '0';
			} while ((pWardTmp->type < 0 || pWardTmp->type >2) && printf("病房类型不合法！请重新输入！\n"));
			break;
		case '2':
			pWardTmp->departmentID = ScanDepartment("请输入新科室录入方式", false);
			break;
		default:
			break;
		}

		PRINT_DIV_THICK();
		printf("当前信息\n");
		PrintWardInfo(pWardTmp, false, true);
	} while (ScanBoolean("修改完成，是否继续修改？(y/n)"));
	pWardTmp = NULL;
	return true;
}

bool DeleteWard(short Wid) {
	//找到前一个节点
	pWardTmp = pWardFront;
	while (pWardTmp->next != NULL && pWardTmp->next->id != Wid) {
		pWardTmp = pWardTmp->next;
	}
	if (pWardTmp->next == NULL) {
		printf("没找到该ID对应的病房\n");
		pWardTmp = NULL;
		return false;
	}
	PrintWardInfo(pWardTmp->next, true, true);
	//有病人不让删
	for (int i = 0; i < MAX_BED_CNT; i++) {
		if (pWardTmp->next->beds[i] != -1) {
			printf("该病房仍有病人住院，禁止删除！\n");
			pWardTmp = NULL;
			return false;
		}
	}
	if (!ScanBoolean("确定要删除这个病房信息吗？(y/n)：")) {
		pWardTmp = NULL;
		return false;
	}
	{
		// ---------- 处理关联记录中的 wardId ----------
		int modifiedCount = 0;

		// 1. 入院记录 (AR)
		AR* arCurr = parFront->next;
		while (arCurr != NULL) {
			if (arCurr->wardId == Wid) {
				arCurr->wardId = -1;
				modifiedCount++;
			}
			arCurr = arCurr->next;
		}

		// 2. 出院记录 (DR)
		DR* drCurr = pdrFront->next;
		while (drCurr != NULL) {
			if (drCurr->wardId == Wid) {
				drCurr->wardId = -1;
				modifiedCount++;
			}
			drCurr = drCurr->next;
		}

		if (modifiedCount > 0) {
			printf("已将 %d 条关联记录中的病房ID标记为已删除。\n", modifiedCount);
		}
	}
	//删除
	Ward* tmp = pWardTmp->next;
	pWardTmp->next = tmp->next;
	if (pWardTmp->next == NULL)pWardRear = pWardTmp;

	_free(tmp, Ward);
	pWardTmp = NULL;

	printf("删除完成！\n");
	sleep(500);
	return true;
}

