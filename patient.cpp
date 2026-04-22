#include "patient.h"

Patient* pPatFront = NULL;
Patient* pPatRear = NULL;
Patient* pPatTmp = NULL;
const char* fPat = "patient.txt";

// 保存患者链表到文本文件（制表符分隔，便于阅读和解析）
bool SavePatToFile() {
	FILE* f = fopen(fPat, "w");
	if (f == NULL) {
		printf("无法创建患者文本文件 %s\n", fPat);
		return false;
	}

	// 跳过空的头节点，只保存实际患者数据
	Patient* cur = (pPatFront != NULL) ? pPatFront->next : NULL;
	int count = 0;

	while (cur != NULL) {
		fprintf(f, "%hd\t%s\t%d\t%s\t%s\t%s\t%hd\t%lld\t%s\n",
			cur->id,
			cur->name,
			cur->gender,
			cur->teleNumber,
			cur->homeAddress,
			cur->PMH,
			cur->wardID,
			(long long)cur->reminAR,    // Money 一般是 long long
			cur->password);
		cur = cur->next;
		count++;
	}

	fclose(f);
	return true;
}

// 从文本文件加载患者数据（替代二进制 LoadPatFromFile）
bool LoadPatFromFile() {
	// 1. 先清空现有链表（保留头节点）
	while (pPatFront != NULL) {
		pPatTmp = pPatFront;
		pPatFront = pPatFront->next;
		_free(pPatTmp, Patient);
	}
	pPatRear = NULL;
	pPatTmp = NULL;

	// 2. 创建头节点
	_alloc(pPatFront, Patient);
	memset(pPatFront, 0, sizeof(Patient));
	pPatFront->id = -1;           // 标记为头节点
	pPatRear = pPatFront;

	// 3. 打开文本文件
	FILE* f = fopen(fPat, "r");
	if (f == NULL) {
		printf("患者文本文件 %s 不存在，将使用空列表。\n", fPat);
		return false;   // 首次运行正常情况
	}

	char line[512];
	int lineNum = 0;
	int loadedCount = 0;

	while (fgets(line, sizeof(line), f)) {
		lineNum++;
		// 去除末尾换行符
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		Patient* newPat;
		_alloc(newPat, Patient);
		memset(newPat, 0, sizeof(Patient));

		long long moneyTemp = 0;
		int fields = sscanf(line, "%hd\t%[^\t]\t%d\t%[^\t]\t%[^\t]\t%[^\t]\t%hd\t%lld\t%[^\n]",
			&newPat->id,
			newPat->name,
			&newPat->gender,
			newPat->teleNumber,
			newPat->homeAddress,
			newPat->PMH,
			&newPat->wardID,
			&moneyTemp,
			newPat->password);

		newPat->reminAR = (Money)moneyTemp;

		if (fields != 9) {
			printf("警告：第 %d 行格式错误（解析到 %d 个字段），跳过。\n", lineNum, fields);
			_free(newPat, Patient);
			continue;
		}

		// 简单验证数据合法性
		if (newPat->id < 0 || newPat->id > 9999) {
			printf("警告：第 %d 行 ID 异常 (%d)，跳过。\n", lineNum, newPat->id);
			_free(newPat, Patient);
			continue;
		}

		// 加入链表尾部
		newPat->next = NULL;
		pPatRear->next = newPat;
		pPatRear = newPat;
		loadedCount++;
	}

	fclose(f);
	return true;
}

Patient* AddPat(short pId, char* name, int gender, char* tele, char* home, char* pmh,char* pass) {
	_alloc(pPatTmp, Patient);
	if (FindPat(pId) != NULL) {
		printf("患者%04d已存在\n", pPatTmp->id);
		_free(pPatTmp, Patient);
		pPatTmp = NULL;
		return NULL;
	}
	pPatTmp->id = pId;
	pPatTmp->gender = gender;
	strcpy(pPatTmp->name, name);
	strcpy(pPatTmp->teleNumber, tele);
	strcpy(pPatTmp->homeAddress, home);
	strcpy(pPatTmp->PMH, pmh);
	strcpy(pPatTmp->password, pass);
	pPatTmp->wardID = -1;
	pPatTmp->reminAR = 0;

	pPatRear->next = pPatTmp;
	pPatRear = pPatRear->next;
	pPatTmp = NULL;
	return pPatRear;
}

void PrintPatInfo(Patient* pat, bool divStyleThick) {
	if (divStyleThick) PRINT_DIV_THICK();
	else PRINT_DIV();

	printf("|   ID：%04d\n", pat->id);
	printf("|   姓名：%s\n", pat->name);
	printf("|   性别：%s\n", pat->gender == 1 ? "男" : "女");
	printf("|   联系电话：%s\n", pat->teleNumber);
	printf("|   家庭住址：%s\n", pat->homeAddress);
	printf("|   既往病史：%s\n", pat->PMH);

	if (pat->wardID != -1) {
		printf("|   住院病房：\n");
		PrintWardInfo(FindWard(pat->wardID), false, false);
	}
	else {
		printf("|   住院病房：未住院\n");
	}

	printf("|   住院余额：");
	PrintMoney(pat->reminAR); printf("\n");

	if (divStyleThick) PRINT_DIV_THICK();
	else PRINT_DIV();
}

void PrintAllPatInfo() {
	PRINT_DIV_THICK();
	printf("|                医院患者信息                |\n");
	pPatTmp = pPatFront->next;
	while (pPatTmp != NULL)
	{
		PrintPatInfo(pPatTmp, false);
		pPatTmp = pPatTmp->next;
	}
	PRINT_DIV_THICK();
	pPatTmp = NULL;
}

Patient* FindPat(short Pid) {
	Patient* tmp;
	tmp = pPatFront->next;
	while (tmp != NULL && tmp->id != Pid) {
		tmp = tmp->next;
	}
	return tmp;
}

int FindAllPatByName(char* name, Patient** ret) {
	Patient* tmp;
	tmp = pPatFront->next;
	int p = 0;
	while (tmp != NULL) {
		if (strcmp(name, tmp->name) == 0) {
			ret[p++] = tmp;
		}
		tmp = tmp->next;
	}
	return p;
}

// 大小写不敏感的子串查找
static const char* stristr(const char* haystack, const char* needle) {
	if (!*needle) return haystack;
	for (; *haystack; ++haystack) {
		const char* h = haystack;
		const char* n = needle;
		while (*h && *n && (tolower((unsigned char)*h) == tolower((unsigned char)*n))) {
			++h;
			++n;
		}
		if (!*n) return haystack;
	}
	return NULL;
}

int FindPatByNameFuzzy(const char* keyword, Patient** ret) {
	if (keyword == NULL || ret == NULL) return 0;

	int count = 0;
	Patient* tmp = pPatFront->next;  // 跳过头节点

	while (tmp != NULL) {
		if (stristr(tmp->name, keyword) != NULL) {
			ret[count++] = tmp;
			// 限制返回数量，避免数组越界（假设调用者传入的数组大小至少为 MAX_PAT_CNT）
			if (count >= MAX_PAT_CNT) break;
		}
		tmp = tmp->next;
	}
	return count;
}

bool ModifyPat(short Pid) {
	pPatTmp = FindPat(Pid);
	if (pPatTmp == NULL) {
		printf("没有找到该ID对应的患者！\n");
		return false;
	}
	char op;
	PRINT_DIV_THICK();
	printf("当前信息\n");
	PrintPatInfo(pPatTmp, true);
	do {
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.修改姓名\n");
		printf("|   2.修改性别\n");
		printf("|   3.修改联系电话\n");
		printf("|   4.修改家庭住址\n");
		printf("|   5.修改既往病史\n");
		printf("|   6.修改密码\n");
		printf("|   0.取消修改\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择修改项：", '0', '6');
		printf("\n");

		switch (op)
		{
		case '1':
			ScanText("新姓名：", pPatTmp->name, NAME_LENGTH);
			break;
		case '2':
			pPatTmp->gender = ScanOption("请选择性别：1.男\t2.女\n", '1', '2') - '0';
			break;
		case '3':
			ScanText("新联系电话：", pPatTmp->teleNumber, SHORT_STR_LENGTH);
			break;
		case '4':
			ScanText("新家庭住址：", pPatTmp->homeAddress, LONG_STR_LENGTH);
			break;
		case '5':
			ScanText("新既往病史：", pPatTmp->PMH, LONG_STR_LENGTH);
			break;
		case '6':
			ScanText("新密码：", pPatTmp->password, SHORT_STR_LENGTH);
			break;
		case '0':
			pPatTmp = NULL;
			return true;
		default:
			break;
		}

		PRINT_DIV_THICK();
		printf("当前信息\n");
		PrintPatInfo(pPatTmp, true);
	} while (ScanBoolean("修改完成，是否继续修改？(y/n)："));

	pPatTmp = NULL;
	return true;
}

bool ModifyPat_pat(short Pid) {
	pPatTmp = FindPat(Pid);
	if (pPatTmp == NULL) {
		printf("没有找到该ID对应的患者！\n");
		return false;
	}
	char op;
	PRINT_DIV_THICK();
	printf("当前信息\n");
	PrintPatInfo(pPatTmp, true);
	do {
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.修改姓名\n");
		printf("|   2.修改性别\n");
		printf("|   3.修改联系电话\n");
		printf("|   4.修改家庭住址\n");
		printf("|   5.修改既往病史\n");
		printf("|   0.取消修改\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择修改项：", '0', '5');
		printf("\n");

		switch (op)
		{
		case '1':
			ScanText("新姓名：", pPatTmp->name, NAME_LENGTH);
			break;
		case '2':
			pPatTmp->gender = ScanOption("请选择性别：1.男\t2.女\n", '1', '2') - '0';
			break;
		case '3':
			ScanText("新联系电话：", pPatTmp->teleNumber, SHORT_STR_LENGTH);
			break;
		case '4':
			ScanText("新家庭住址：", pPatTmp->homeAddress, LONG_STR_LENGTH);
			break;
		case '5':
			ScanText("新既往病史：", pPatTmp->PMH, LONG_STR_LENGTH);
			break;
		case '0':
			pPatTmp = NULL;
			return true;
		default:
			break;
		}

		PRINT_DIV_THICK();
		printf("当前信息\n");
		PrintPatInfo(pPatTmp, true);
	} while (ScanBoolean("修改完成，是否继续修改？(y/n)："));

	pPatTmp = NULL;
	return true;
}

bool DeletePat(short Pid) {
	// 找到前一个节点
	pPatTmp = pPatFront;
	while (pPatTmp->next != NULL && pPatTmp->next->id != Pid) {
		pPatTmp = pPatTmp->next;
	}
	if (pPatTmp->next == NULL) {
		printf("没找到该ID对应的患者\n");
		pPatTmp = NULL;
		return false;
	}
	RR* currReg = active_prrFront;
	while (currReg != NULL && currReg->patId != Pid) {
		currReg = currReg->next;
	}
	if (currReg != NULL) {
		printf("该患者仍有未处理的挂号记录，禁止删除！\n");
		pPatTmp = NULL;
		return false;
	}
	Patient* targetPat = pPatTmp->next;
	if (targetPat->wardID != -1) {
		printf("患者正在住院中，禁止删除信息！\n");
		pPatTmp = NULL;
		return false;
	}
	PrintPatInfo(targetPat, true);
	if (!ScanBoolean("确定要删除这名患者信息吗？(y/n)：")) {
		pPatTmp = NULL;
		return false;
	}
	//标记
	{
		int modifiedCount = 0;

		// 1. 挂号记录 (RR)
		RR* rrCurr = prrFront->next;
		while (rrCurr != NULL) {
			if (rrCurr->patId == Pid) {
				rrCurr->patId = -1;
				modifiedCount++;
			}
			rrCurr = rrCurr->next;
		}

		// 2. 问诊记录 (CR)
		CR* crCurr = pcrFront->next;
		while (crCurr != NULL) {
			if (crCurr->patId == Pid) {
				crCurr->patId = -1;
				modifiedCount++;
			}
			crCurr = crCurr->next;
		}

		// 3. 检查记录 (ER)
		ER* erCurr = perFront->next;
		while (erCurr != NULL) {
			if (erCurr->patId == Pid) {
				erCurr->patId = -1;
				modifiedCount++;
			}
			erCurr = erCurr->next;
		}

		// 4. 入院记录 (AR)
		AR* arCurr = parFront->next;
		while (arCurr != NULL) {
			if (arCurr->patId == Pid) {
				arCurr->patId = -1;
				modifiedCount++;
			}
			arCurr = arCurr->next;
		}

		// 5. 出院记录 (DR)
		DR* drCurr = pdrFront->next;
		while (drCurr != NULL) {
			if (drCurr->patId == Pid) {
				drCurr->patId = -1;
				modifiedCount++;
			}
			drCurr = drCurr->next;
		}

		// 6. 处方记录 (MR)
		MR* mrCurr = pmrFront->next;
		while (mrCurr != NULL) {
			if (mrCurr->patId == Pid) {
				mrCurr->patId = -1;
				modifiedCount++;
			}
			mrCurr = mrCurr->next;
		}

		printf("已将 %d 条关联记录的患者ID标记为已删除。\n", modifiedCount);
	}

	// 从患者链表中删除节点
	Patient* tmp = targetPat;
	pPatTmp->next = tmp->next;
	if (pPatTmp->next == NULL)
		pPatRear = pPatTmp;

	_free(tmp, Patient);
	pPatTmp = NULL;

	printf("患者信息及其所有关联记录已删除完成！\n");
	sleep(500);
	return true;
}

