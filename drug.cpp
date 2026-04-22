#include "drug.h"
Drug* pDrugFront = NULL;
Drug* pDrugRear = NULL;
Drug* pDrugTmp = NULL;
const char* fDrug = "drug.txt";

void LoadDrugFromFile() {
	while (pDrugFront != NULL) {
		pDrugTmp = pDrugFront;
		pDrugFront = pDrugFront->next;
		_free(pDrugTmp, Drug);
	}
	pDrugRear = NULL;
	pDrugTmp = NULL;

	_alloc(pDrugFront, Drug);
	memset(pDrugFront, 0, sizeof(Drug));
	pDrugFront->id = -1;
	pDrugRear = pDrugFront;

	FILE* f = fopen(fDrug, "r");
	if (f == NULL) {
		printf("药品文本文件 %s 不存在，将使用空列表。\n", fDrug);
		return;
	}

	char line[512];
	int lineNum = 0;
	while (fgets(line, sizeof(line), f)) {
		lineNum++;
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(pDrugTmp, Drug);
		memset(pDrugTmp, 0, sizeof(Drug));

		long long priceTemp = 0;
		int fields = sscanf(line, "%hd\t%[^\t]\t%[^\t]\t%[^\t]\t%d\t%lld\t%hd\t%[^\n]",
			&pDrugTmp->id,
			pDrugTmp->name,
			pDrugTmp->tradeName,
			pDrugTmp->altName,
			&pDrugTmp->stock,
			&priceTemp,
			&pDrugTmp->departmentID,
			pDrugTmp->description);

		pDrugTmp->price = (Money)priceTemp;

		if (fields != 8) {
			printf("警告：药品文件第 %d 行格式错误（解析到 %d 个字段），跳过。\n", lineNum, fields);
			_free(pDrugTmp, Drug);
			continue;
		}

		pDrugTmp->next = NULL;
		pDrugRear->next = pDrugTmp;
		pDrugRear = pDrugTmp;
	}
	fclose(f);
	pDrugTmp = NULL;
}

bool SaveDrugToFile() {
	FILE* f = fopen(fDrug, "w");
	if (f == NULL) {
		printf("无法创建药品文本文件 %s，放弃保存。\n", fDrug);
		return false;
	}

	Drug* cur = pDrugFront->next;
	int count = 0;
	while (cur != NULL) {
		fprintf(f, "%hd\t%s\t%s\t%s\t%d\t%lld\t%hd\t%s\n",
			cur->id,
			cur->name,
			cur->tradeName,
			cur->altName,
			cur->stock,
			(long long)cur->price,
			cur->departmentID,
			cur->description);
		cur = cur->next;
		count++;
	}

	fclose(f);
	return true;
}

void AddDrug() {
	do {
		_alloc(pDrugTmp, Drug);

		ScanShort("请输入药品ID：", &pDrugTmp->id, false);
		if (FindDrug(pDrugTmp->id) != NULL) {
			printf("药品编号%04d已存在\n", pDrugTmp->id);
			_free(pDrugTmp, Drug);
			pDrugTmp = NULL;
			continue;
		}
		ScanText("请输入药品通用名：", pDrugTmp->name, NAME_LENGTH);
		ScanText("（选填，没有可填无）请输入药品商品名：", pDrugTmp->tradeName, NAME_LENGTH);
		ScanText("（选填，没有可填无）请输入药品别名：", pDrugTmp->altName, NAME_LENGTH);
		do {
			ScanInt("请输入药品库存：", &pDrugTmp->stock);
		} while ((pDrugTmp->stock) < 0 && printf("药品库存不合法！请重新输入！\n"));
		Money price = ScanMoney("请输入药品单价(注：小于一分钱的金额将被舍去)：");
		pDrugTmp->price = price;
		pDrugTmp->departmentID = ScanDepartment("请选择科室录入方式", true);
		ScanText("请输入药品备注(若没有可填无)：", pDrugTmp->description, LONG_STR_LENGTH);

		pDrugRear->next = pDrugTmp;
		pDrugRear = pDrugRear->next;
		pDrugTmp = NULL;
	} while (ScanBoolean("是否继续添加药品？(y/n)"));
}

void PrintDrugInfo(Drug* drug,bool divStyleThick) {
	if (divStyleThick)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   ID：%04d\n", drug->id);
	printf("|   通用名：%s\n", drug->name);
	printf("|   商品名：%s\n", drug->tradeName);
	printf("|     别名：%s\n", drug->altName);
	printf("|   药品库存：%d\n", drug->stock);
	printf("|   药品单价：");
	PrintMoney(drug->price); printf("\n");
	Department* depTmp = NULL;
	depTmp = FindDepByID(drug->departmentID);
	printf("|   所属科室：%s\n", depTmp == NULL ? "无所属科室" : depTmp->name);
	printf("|   备注：%s\n", drug->description);
	if (divStyleThick)PRINT_DIV_THICK();
	else PRINT_DIV();
}

void PrintAllDrugInfo() {
	PRINT_DIV_THICK();
	printf("|                医院药品信息                |\n");
	pDrugTmp = pDrugFront->next;
	while (pDrugTmp != NULL)
	{
		PrintDrugInfo(pDrugTmp, false);
		pDrugTmp = pDrugTmp->next;
	}
	PRINT_DIV_THICK();
	pDrugTmp = NULL;
}

Drug* FindDrug(short Did) {
	Drug* tmp;
	tmp = pDrugFront->next;
	while (tmp != NULL && tmp->id != Did) {
		tmp = tmp->next;
	}
	return tmp;
}

int FindAllDrugByDepartment(Department* dep, Drug** ret,bool canFF) {
	Drug* tmp;
	tmp = pDrugFront->next;
	int p = 0;
	while (tmp != NULL) {
		if (tmp->departmentID == dep->id) {
			ret[p++] = tmp;
		}
		else if (canFF) {
			if (tmp->departmentID == -1) {
				ret[p++] = tmp;
			}
		}
		tmp = tmp->next;
	}
	return p;
}

int FindAllDrug(Drug** ret) {
	Drug* tmp;
	tmp = pDrugFront->next;
	int p = 0;
	while (tmp != NULL) {
		ret[p++] = tmp;
		tmp = tmp->next;
	}
	return p;
}

bool ModifyDrug(short Did) {
	pDrugTmp = FindDrug(Did);
	if (pDrugTmp == NULL) {
		printf("没找到该ID对应的药品\n");
		return false;
	}
	char op;
	Money price;
	PRINT_DIV_THICK();
	printf("当前信息\n");
	PrintDrugInfo(pDrugTmp, true);
	do {
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.修改药品通用名\n");
		printf("|   2.修改药品商品名\n");
		printf("|   3.修改药品别名\n");
		printf("|   4.修改药品库存\n");
		printf("|   5.修改药品单价\n");
		printf("|   6.修改药品所属部门\n");
		printf("|   7.修改药品备注\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择修改项：", '1', '7');
		printf("\n");
		switch (op)
		{
		case '1':
			ScanText("新药品通用名：", pDrugTmp->name, NAME_LENGTH);
			break;
		case '2':
			ScanText("新药品商品名：", pDrugTmp->tradeName, NAME_LENGTH);
			break;
		case '3':
			ScanText("新药品别名：", pDrugTmp->altName, NAME_LENGTH);
			break;
		case '4':
			ScanInt("新药品库存：", &pDrugTmp->stock);
			break;
		case '5':
			PRINT_DIV_THICK();
			printf("| !!  法律风险警告 !!\n");
			printf("| 修改药品单价属于医疗收费核心数据，\n");
			printf("| 擅自篡改金额涉嫌违反《中华人民共和国价格法》\n");
			printf("| 及《中华人民共和国刑法》诈骗罪，最高可处10年以上有期徒刑！\n");
			printf("| 请确认操作合法合规，否则将承担全部法律责任！\n");
			PRINT_DIV_THICK();
			if (!ScanBoolean("仍然要修改吗？(y/n)"))break;
			price = ScanMoney("请输入药品单价(注：小于一分钱的金额将被舍去)：");
			pDrugTmp->price = price;
			break;
		case '6':
			pDrugTmp->departmentID = ScanDepartment("请输入新科室录入方式", true);
			break;
		case '7':
			ScanText("新药品备注：", pDrugTmp->description, LONG_STR_LENGTH);
			break;
		default:
			break;
		}

		PRINT_DIV_THICK();
		printf("当前信息\n");
		PrintDrugInfo(pDrugTmp, true);
	} while (ScanBoolean("修改完成，是否继续修改？(y/n)"));
	pDrugTmp = NULL;
	return true;
}

bool DeleteDrug(short Did) {
	//找到前一个节点
	pDrugTmp = pDrugFront;
	while (pDrugTmp->next != NULL && pDrugTmp->next->id != Did) {
		pDrugTmp = pDrugTmp->next;
	}
	if (pDrugTmp->next == NULL) {
		printf("没找到该ID对应的药品\n");
		pDrugTmp = NULL;
		return false;
	}
	PrintDrugInfo(pDrugTmp->next, true);
	if (!ScanBoolean("确定要删除这个药品信息吗？(y/n)：")) {
		pDrugTmp = NULL;
		return false;
	}
	{
		// ---------- 处理关联的处方记录（MR） ----------
		// 遍历所有 MR，将药品 ID 替换为 -1，数量清零
		MR* currMR = pmrFront->next;
		int modifiedMRCount = 0;
		while (currMR != NULL) {
			bool changed = false;
			for (int i = 0; i < currMR->medCnt; i++) {
				if (currMR->medList[i] == Did) {
					currMR->medList[i] = -1;      // 标记药品已删除
					currMR->medCntList[i] = 0;     // 数量清零
					changed = true;
				}
			}
			if (changed) {
				modifiedMRCount++;
			}
			currMR = currMR->next;
		}
		if (modifiedMRCount > 0) {
			printf("已将 %d 条处方记录中的该药品标记为已删除。\n", modifiedMRCount);
		}
	}
	//删除
	Drug* tmp = pDrugTmp->next;
	pDrugTmp->next = tmp->next;
	if (pDrugTmp->next == NULL)pDrugRear = pDrugTmp;
	_free(tmp, Drug);
	pDrugTmp = NULL;

	printf("删除完成！\n");
	sleep(500);
	return true;
}

bool checkDrugValid(Drug* drug, int count) {
	//理论上跑不到
	if (drug == NULL) {
		printf("找不到药品(checkDrugValid)！\n");
		return false;
	}
	if (count <= 0) {
		printf("药品数量必须大于 0！\n");
		return false;
	}
	if (drug->stock < count) {
		printf("药品数量不足，拒绝发药！\n（要求数量：%d，库存数量：%d）\n",
			count, drug->stock);
		return false;
	}
	return true;
}

bool stockIn(Drug* drug, int count) {
	if (drug == NULL) {
		printf("找不到药品(stockIn)！\n");
		return false;
	}
	if (count <= 0) {
		printf("药品数量必须大于 0！\n");
		return false;
	}
	drug->stock += count;
	return true;
}
bool stockOut(Drug* drug, int count) {
	if (checkDrugValid(drug, count)) {
		drug->stock -= count;
		return true;
	}
	return false;
}

bool drugLowWarning() {
	Drug* drugs[MAX_MEDICINE_CNT];
	int drugs_siz = FindAllDrug(drugs);
	bool hasLowCnt = false;
	for (int i = 0; i < drugs_siz; i++) {
		if (drugs[i]->stock <= LOWEST_MEDICINE_CNT) {
			printf("警告：%s（ID：%04d）药品数量低！\n", drugs[i]->name, drugs[i]->id);
			hasLowCnt = true;
		}
	}
	return hasLowCnt;
}


