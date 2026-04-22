#include "department.h"
Department* pDepFront = NULL;
Department* pDepRear = NULL;
Department* pDepTmp = NULL;
const char* fDep = "department.txt";//文件路径

void LoadDepFromFile() {
	// 清空现有链表
	while (pDepFront != NULL) {
		pDepTmp = pDepFront;
		pDepFront = pDepFront->next;
		_free(pDepTmp, Department);
	}
	pDepRear = NULL;
	pDepTmp = NULL;

	// 创建头节点
	_alloc(pDepFront, Department);
	memset(pDepFront, 0, sizeof(Department));
	pDepFront->id = -1;
	pDepRear = pDepFront;

	FILE* f = fopen(fDep, "r");
	if (f == NULL) {
		printf("科室文本文件 %s 不存在，将使用空列表。\n", fDep);
		return;
	}

	char line[512];
	int lineNum = 0;
	while (fgets(line, sizeof(line), f)) {
		lineNum++;
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(pDepTmp, Department);
		memset(pDepTmp, 0, sizeof(Department));

		int fields = sscanf(line, "%hd\t%[^\t]\t%[^\t]\t%[^\n]",
			&pDepTmp->id,
			pDepTmp->name,
			pDepTmp->teleNumber,
			pDepTmp->description);

		if (fields != 4) {
			printf("警告：科室文件第 %d 行格式错误（解析到 %d 个字段），跳过。\n", lineNum, fields);
			_free(pDepTmp, Department);
			continue;
		}

		pDepTmp->next = NULL;
		pDepRear->next = pDepTmp;
		pDepRear = pDepTmp;
	}
	fclose(f);
	pDepTmp = NULL;
}

bool SaveDepToFile() {
	FILE* f = fopen(fDep, "w");
	if (f == NULL) {
		printf("无法创建科室文本文件 %s，放弃保存。\n", fDep);
		return false;
	}

	Department* cur = pDepFront->next;  // 跳过头节点
	int count = 0;
	while (cur != NULL) {
		fprintf(f, "%hd\t%s\t%s\t%s\n",
			cur->id,
			cur->name,
			cur->teleNumber,
			cur->description);
		cur = cur->next;
		count++;
	}

	fclose(f);
	return true;
}

Department* FindDepByID(short Did) {
	Department* tmp;
	tmp = pDepFront->next;
	while (tmp != NULL && tmp->id != Did) {
		tmp = tmp->next;
	}
	return tmp;
}

Department* FindDepByName(char* name) {
	Department* tmp;
	tmp = pDepFront->next;
	while (tmp != NULL && strcmp(name, tmp->name) != 0) {
		tmp = tmp->next;
	}
	return tmp;
}

int FindAllDep(Department** ret) {
	Department* tmp;
	tmp = pDepFront->next;
	int p = 0;
	while (tmp != NULL) {
		ret[p++] = tmp;
		tmp = tmp->next;
	}
	return p;
}

bool AddDep() {
	do {
		Department* tmp[10];
		if (FindAllDep(tmp) > MAX_DEP_CNT) {
			printf("科室数量已达上限，无法继续添加！\n");
			return false;
		}
		_alloc(pDepTmp, Department);

		ScanShort("请输入科室ID：", &pDepTmp->id, false);
		if (FindDepByID(pDepTmp->id) != NULL) {
			printf("科室编号%04d已存在\n", pDepTmp->id);
			_free(pDepTmp, Department);
			pDepTmp = NULL;
			continue;
		}
		ScanText("请输入科室名称：", pDepTmp->name, NAME_LENGTH);
		ScanText("请输入科室联系电话：", pDepTmp->teleNumber, SHORT_STR_LENGTH);
		ScanText("请输入科室备注(若没有可填无)：", pDepTmp->description, LONG_STR_LENGTH);

		pDepRear->next = pDepTmp;
		pDepRear = pDepRear->next;
		pDepTmp = NULL;
	} while (ScanBoolean("是否继续添加科室？(y/n)"));
	return true;
}

void PrintDepInfo(Department* dep, bool printDetail) {
	PRINT_DIV_THICK();
	printf("|   ID：%04d\n", dep->id);
	printf("|   科室名称：%s\n", dep->name);
	printf("|   联系电话：%s\n", dep->teleNumber);
	printf("|   备注：%s\n", dep->description);
	if(printDetail){
		Doctor* docs[100];
		int docs_siz = FindAllDocByDepartment(dep, docs);
		PRINT_DIV();
		printf("|   下属医生：\n");
		if (docs_siz == 0)PRINT_DIV(), printf("|   无\n");
		else{
			for (int i = 0; i < docs_siz; i++) {
				PrintDocInfo(docs[i], false);
			}
		}
		Drug* drugs[50];
		int drugs_siz = FindAllDrugByDepartment(dep, drugs, false);
		PRINT_DIV();
		printf("|   下属药品：\n");
		if (drugs_siz == 0)PRINT_DIV(), printf("|   无\n");
		else {
			for (int i = 0; i < drugs_siz; i++) {
				PrintDrugInfo(drugs[i], false);
			}
		}
		Ward* wards[100];
		int wards_siz = FindAllWardByDepartment(dep, wards);
		PRINT_DIV();
		printf("|   下属病房：\n");
		if (wards_siz == 0)PRINT_DIV(), printf("|   无\n");
		else {
			for (int i = 0; i < wards_siz; i++) {
				PrintWardInfo(wards[i], true, false);
			}
		}
	}
	PRINT_DIV_THICK();
}

void PrintAllDepInfo() {
	PRINT_DIV_THICK();
	printf("|                医院科室信息                |\n");
	pDepTmp = pDepFront->next;
	while (pDepTmp != NULL)
	{
		PrintDepInfo(pDepTmp, true);
		pDepTmp = pDepTmp->next;
	}
	PRINT_DIV_THICK();
	pDepTmp = NULL;
}

bool ModifyDep(short Did) {
	pDepTmp = FindDepByID(Did);
	if (pDepTmp == NULL) {
		printf("没找到该ID对应的科室\n");
		return false;
	}
	char op;
	PRINT_DIV_THICK();
	printf("当前信息\n");
	PrintDepInfo(pDepTmp, false);
	do {
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.修改科室名称\n");
		printf("|   2.修改科室联系电话\n");
		printf("|   3.修改科室备注\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择修改项：", '1', '3');
		printf("\n");
		switch (op)
		{
		case '1':
			ScanText("新科室名称：", pDepTmp->name, NAME_LENGTH);
			break;
		case '2':
			ScanText("新科室联系电话：", pDepTmp->teleNumber, SHORT_STR_LENGTH);
			break;
		case '3':
			ScanText("新科室备注：", pDepTmp->description, LONG_STR_LENGTH);
			break;
		default:
			break;
		}

		PRINT_DIV_THICK();
		printf("当前信息\n");
		PrintDepInfo(pDepTmp, false);
	} while (ScanBoolean("修改完成，是否继续修改？(y/n)"));
	pDepTmp = NULL;
	return true;
}

bool DeleteDep(short Did) {
	//找到前一个节点
	pDepTmp = pDepFront;
	while (pDepTmp->next != NULL && pDepTmp->next->id != Did) {
		pDepTmp = pDepTmp->next;
	}
	if (pDepTmp->next == NULL) {
		printf("没找到该ID对应的科室\n");
		pDepTmp = NULL;
		return false;
	}
	PrintDepInfo(pDepTmp->next, true);
	
	Doctor* docs[100];
	int docs_siz = FindAllDocByDepartment(pDepTmp->next, docs);
	if (docs_siz != 0) {
		printf("该科室仍有下属医生！禁止删除该科室\n");
		pDepTmp = NULL;
		return false;
	}
	Drug* drugs[100];
	int drugs_siz = FindAllDrugByDepartment(pDepTmp->next, drugs, false);
	if (drugs_siz != 0) {
		printf("该科室仍有下属药品！禁止删除该科室\n");
		pDepTmp = NULL;
		return false;
	}
	Ward* wards[100];
	int wards_siz = FindAllWardByDepartment(pDepTmp->next, wards);
	if (wards_siz != 0) {
		printf("该科室仍有下属病房！禁止删除该科室\n");
		pDepTmp = NULL;
		return false;
	}
	if (!ScanBoolean("确定要删除这个科室信息吗？(y/n)：")) {
		pDepTmp = NULL;
		return false;
	}
	{
		// ---------- 处理关联记录中的 depId ----------
		int modifiedCount = 0;

		// 1. 挂号记录 (RR)
		RR* rrCurr = prrFront->next;
		while (rrCurr != NULL) {
			if (rrCurr->depId == Did) {
				rrCurr->depId = -1;
				modifiedCount++;
			}
			rrCurr = rrCurr->next;
		}

		// 2. 问诊记录 (CR)
		CR* crCurr = pcrFront->next;
		while (crCurr != NULL) {
			if (crCurr->depId == Did) {
				crCurr->depId = -1;
				modifiedCount++;
			}
			crCurr = crCurr->next;
		}

		// 3. 检查记录 (ER)
		ER* erCurr = perFront->next;
		while (erCurr != NULL) {
			if (erCurr->depId == Did) {
				erCurr->depId = -1;
				modifiedCount++;
			}
			erCurr = erCurr->next;
		}

		// 4. 入院记录 (AR)
		AR* arCurr = parFront->next;
		while (arCurr != NULL) {
			if (arCurr->depId == Did) {
				arCurr->depId = -1;
				modifiedCount++;
			}
			arCurr = arCurr->next;
		}

		// 5. 出院记录 (DR)
		DR* drCurr = pdrFront->next;
		while (drCurr != NULL) {
			if (drCurr->depId == Did) {
				drCurr->depId = -1;
				modifiedCount++;
			}
			drCurr = drCurr->next;
		}

		if (modifiedCount > 0) {
			printf("已将 %d 条关联记录中的科室ID标记为已删除。\n", modifiedCount);
		}
	}
	//删除
	Department* tmp = pDepTmp->next;
	pDepTmp->next = tmp->next;
	if (pDepTmp->next == NULL)pDepRear = pDepTmp;

	_free(tmp, Department);
	pDepTmp = NULL;

	printf("删除完成！\n");
	sleep(500);
	return true;
}


short ScanDepartment(const char* str,bool canFF) {
	do {
		printf("%s", str);
		char op = ScanOption(" 1.ID录入\t2.名称录入\t", '1', '2');
		Department* depTmp = NULL;
		if (op == '1') {
			short tid;
			ScanShort("请输入科室ID：", &tid, canFF);
			depTmp = FindDepByID(tid);
		}
		else if (op == '2') {
			char tname[NAME_LENGTH];
			ScanText("请输入科室名称：", tname, NAME_LENGTH);
			depTmp = FindDepByName(tname);
		}
		if (depTmp == NULL) {
			printf("未找到科室！\n");
			if (ScanBoolean("是否录入无所属部门？(y/n)")) {
				break;
			}
			printf("请检查输入是否正确！\n");
			continue;
		}
		PrintDepInfo(depTmp, false);
		if(ScanBoolean("确定录入这个科室吗？(y/n)")){
			return depTmp->id;
		}
	} while (!ScanBoolean("是否放弃添加？(y/n)"));
	return -1;
}


