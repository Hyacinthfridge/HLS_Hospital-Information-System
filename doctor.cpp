#include "doctor.h"

Doctor* pDocFront = NULL;
Doctor* pDocRear = NULL;
Doctor* pDocTmp = NULL;
const char* fDoc = "doctor.txt";//文件路径

void LoadDocFromFile() {
	while (pDocFront != NULL) {
		pDocTmp = pDocFront;
		pDocFront = pDocFront->next;
		_free(pDocTmp, Doctor);
	}
	pDocRear = NULL;
	pDocTmp = NULL;

	_alloc(pDocFront, Doctor);
	memset(pDocFront, 0, sizeof(Doctor));
	pDocFront->id = -1;
	pDocRear = pDocFront;

	FILE* f = fopen(fDoc, "r");
	if (f == NULL) {
		printf("医生文本文件 %s 不存在，将使用空列表。\n", fDoc);
		return;
	}

	char line[512];
	int lineNum = 0;
	while (fgets(line, sizeof(line), f)) {
		lineNum++;
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(pDocTmp, Doctor);
		memset(pDocTmp, 0, sizeof(Doctor));

		long long t1, t2;
		int fields = sscanf(line, "%hd\t%[^\t]\t%[^\t]\t%hd\t%lld\t%lld\t%[^\n]",
			&pDocTmp->id,
			pDocTmp->name,
			pDocTmp->duty,
			&pDocTmp->departmentID,
			&t1,
			&t2,
			pDocTmp->password);

		pDocTmp->workTime[0] = (time_t)t1;
		pDocTmp->workTime[1] = (time_t)t2;

		if (fields != 7) {
			printf("警告：医生文件第 %d 行格式错误（解析到 %d 个字段），跳过。\n", lineNum, fields);
			_free(pDocTmp, Doctor);
			continue;
		}

		pDocTmp->next = NULL;
		pDocRear->next = pDocTmp;
		pDocRear = pDocTmp;
	}
	fclose(f);
	pDocTmp = NULL;
}

bool SaveDocToFile() {
	FILE* f = fopen(fDoc, "w");
	if (f == NULL) {
		printf("无法创建医生文本文件 %s，放弃保存。\n", fDoc);
		return false;
	}

	Doctor* cur = pDocFront->next;
	int count = 0;
	while (cur != NULL) {
		fprintf(f, "%hd\t%s\t%s\t%hd\t%lld\t%lld\t%s\n",
			cur->id,
			cur->name,
			cur->duty,
			cur->departmentID,
			(long long)cur->workTime[0],
			(long long)cur->workTime[1],
			cur->password);
		cur = cur->next;
		count++;
	}

	fclose(f);
	return true;
}

void AddDoc() {
	do {
		_alloc(pDocTmp, Doctor);

		ScanShort("请输入医生ID：", &pDocTmp->id, false);
		if (FindDocByID(pDocTmp->id) != NULL) {
			printf("医生%04d已存在！\n", pDocTmp->id);
			_free(pDocTmp, Doctor);
			pDocTmp = NULL;
			continue;
		}
		ScanText("请输入医生姓名：", pDocTmp->name, NAME_LENGTH);
		ScanText("请输入医生职称：", pDocTmp->duty, SHORT_STR_LENGTH);
		pDocTmp->departmentID = ScanDepartment("请选择科室录入方式", false);
		bool timeValid = false;
		do{
			pDocTmp->workTime[0] = ScanTime("请输入医生工作开始时间：");
			pDocTmp->workTime[1] = ScanTime("请输入医生工作结束时间：");
			if (pDocTmp->workTime[0] >= pDocTmp->workTime[1]) {
				printf("提示：开始时间晚于结束时间，系统将自动视为【次日结束】\n");
				if (ScanBoolean("是否确认该排班？(y/n)：")) {
					timeValid = true;
				}
			}
			else {
				timeValid = true;
			}
		} while (!timeValid);
		printf("注：医生密码默认值为 1 ，请提醒医生首次登录后修改密码！\n");
		strcpy(pDocTmp->password, "1");
		pDocRear->next = pDocTmp;
		pDocRear = pDocRear->next;
		pDocTmp = NULL;
	} while (ScanBoolean("是否继续添加医生？(y/n)："));
}

void PrintDocInfo(Doctor* doc,bool divStyleThick) {
	if (divStyleThick)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   ID：%04d\n",doc->id);
	printf("|   姓名：%s\n", doc->name);
	printf("|   职称：%s\n", doc->duty);
	{
		Department* depTmp = NULL;
		depTmp = FindDepByID(doc->departmentID);
		if (depTmp == NULL) {
			printf("该医生数据损坏，请联系管理员！\n");
			return;
		}
		printf("|   所属科室：%s\n",depTmp->name);
	}
	{
		struct tm pTimeS, pTimeE;
		LocalTime(&pTimeS, &doc->workTime[0]);
		LocalTime(&pTimeE, &doc->workTime[1]);
		printf("|   工作时间：%02d:%02d ~ %02d:%02d",
			pTimeS.tm_hour, pTimeS.tm_min, pTimeE.tm_hour, pTimeE.tm_min);
		if (pTimeS.tm_hour >= pTimeE.tm_hour)if(pTimeS.tm_min >= pTimeE.tm_min)printf("（次日）");
		printf("\n");
	}
	if (divStyleThick)PRINT_DIV_THICK();
	else PRINT_DIV();
}

void PrintAllDocInfo() {
	PRINT_DIV_THICK();
	printf("|                医院医生名单                |\n");
	pDocTmp = pDocFront->next;
	while (pDocTmp != NULL)
	{
		PrintDocInfo(pDocTmp,true);
		pDocTmp = pDocTmp->next;
	}
	PRINT_DIV_THICK();
	pDocTmp = NULL;
}

Doctor* FindDocByID(short Did) {
	Doctor* tmp;
	tmp = pDocFront->next;
	while (tmp != NULL && tmp->id != Did) {
		tmp = tmp->next;
	}
	return tmp;
}

int FindAllDocByDepartment(Department* dep,Doctor** ret) {
	Doctor* tmp;
	tmp = pDocFront->next;
	int p = 0;
	while (tmp != NULL) {
		if (tmp->departmentID == dep->id) {
			ret[p++] = tmp;
		}
		tmp = tmp->next;
	}
	return p;
}

bool ModifyDoc(short Did) {
	pDocTmp = FindDocByID(Did);
	if (pDocTmp == NULL) {
		printf("没有找到该ID对应的医生！\n");
		return false;
	}
	char op;
	bool flag = false;
	Department* depTmp = NULL;
	short tid;
	char tname[NAME_LENGTH];
	PRINT_DIV_THICK();
	printf("当前信息\n");
	PrintDocInfo(pDocTmp,true);
	do{
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.修改姓名\n");
		printf("|   2.修改职称\n");
		printf("|   3.修改部门\n");
		printf("|   4.修改工作时间\n");
		printf("|   5.修改密码\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择修改项：", '1', '5');
		printf("\n");
		bool timeValid = false;
		switch (op)
		{
		case '1':
			ScanText("新名称：", pDocTmp->name, NAME_LENGTH);
			break;
		case '2':
			ScanText("新职称：", pDocTmp->duty, SHORT_STR_LENGTH);
			break;
		case '3':
			pDocTmp->departmentID = ScanDepartment("请输入新科室录入方式",false);
			break;
		case '4':
			do {
				timeValid = false;
				pDocTmp->workTime[0] = ScanTime("请输入工作开始时间：");
				pDocTmp->workTime[1] = ScanTime("请输入工作结束时间：");
				if (pDocTmp->workTime[0] >= pDocTmp->workTime[1]) {
					printf("提示：开始时间晚于结束时间，系统将自动视为【次日结束】\n");
					if (ScanBoolean("是否确认该排班？(y/n)：")) {
						timeValid = true;
					}
				}
				else {
					timeValid = true;
				}
			} while (!timeValid);
			break;
		case '5':
			ScanText("新密码：", pDocTmp->password, SHORT_STR_LENGTH);
			break;
		default:
			break;
		}
		PRINT_DIV_THICK();
		printf("当前信息\n");
		PrintDocInfo(pDocTmp,true);
	} while (ScanBoolean("修改完成，是否继续修改？(y/n)："));
	pDocTmp = NULL;
	return true;
}

bool DeleteDoc(short Did) {
	//找到前一个节点
	pDocTmp = pDocFront;
	while (pDocTmp->next != NULL && pDocTmp->next->id != Did) {
		pDocTmp = pDocTmp->next;
	}
	if (pDocTmp->next == NULL) {
		printf("没找到该ID对应的医生\n");
		pDocTmp = NULL;
		return false;
	}
	RR* currReg = active_prrFront;
	while (currReg != NULL && currReg->docId != pDocTmp->id) {
		currReg = currReg->next;
	}
	if (currReg != NULL) {
		printf("该医生仍有未处理的挂号记录，禁止删除！\n");
		pDocTmp = NULL;
		return false;
	}
	PrintDocInfo(pDocTmp->next, true);
	if (!ScanBoolean("确定要删除这个医生信息吗？(y/n)：")) {
		pDocTmp = NULL;
		return false;
	}
	{
		// ---------- 遍历所有记录类型，将关联的 docId 改为 -1 ----------
		int modifiedCount = 0;

		// 1. 挂号记录 (RR)
		RR* rrCurr = prrFront->next;
		while (rrCurr != NULL) {
			if (rrCurr->docId == Did) {
				rrCurr->docId = -1;
				modifiedCount++;
			}
			rrCurr = rrCurr->next;
		}

		// 2. 问诊记录 (CR)
		CR* crCurr = pcrFront->next;
		while (crCurr != NULL) {
			if (crCurr->docId == Did) {
				crCurr->docId = -1;
				modifiedCount++;
			}
			crCurr = crCurr->next;
		}

		// 3. 检查记录 (ER)
		ER* erCurr = perFront->next;
		while (erCurr != NULL) {
			if (erCurr->docId == Did) {
				erCurr->docId = -1;
				modifiedCount++;
			}
			erCurr = erCurr->next;
		}

		// 4. 入院记录 (AR)
		AR* arCurr = parFront->next;
		while (arCurr != NULL) {
			if (arCurr->docId == Did) {
				arCurr->docId = -1;
				modifiedCount++;
			}
			arCurr = arCurr->next;
		}

		// 5. 出院记录 (DR)
		DR* drCurr = pdrFront->next;
		while (drCurr != NULL) {
			if (drCurr->docId == Did) {
				drCurr->docId = -1;
				modifiedCount++;
			}
			drCurr = drCurr->next;
		}

		// 6. 处方记录 (MR)
		MR* mrCurr = pmrFront->next;
		while (mrCurr != NULL) {
			if (mrCurr->docId == Did) {
				mrCurr->docId = -1;
				modifiedCount++;
			}
			mrCurr = mrCurr->next;
		}

		if (modifiedCount > 0) {
			printf("已将 %d 条关联记录中的医生ID标记为已删除。\n", modifiedCount);
		}
	}
	//删除
	Doctor* tmp = pDocTmp->next;
	pDocTmp->next = tmp->next;
	if (pDocTmp->next == NULL)pDocRear = pDocTmp;

	_free(tmp, Doctor);
	pDocTmp = NULL;

	printf("删除完成！\n");
	sleep(500);
	return true;
}
