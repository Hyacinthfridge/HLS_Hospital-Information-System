#include "registerSys.h"

RR* active_prrFront = NULL;
RR* active_prrTmp = NULL;
RR* active_prrRear = NULL;

const char* fRR_Act = "rregister.dat";
//挂号时间表：00:00~06:00 06:00~12:00 12:00~18:00 18:00`次日00:00
const int regTime_default[4][2] = { {0,6},{6,12},{12,18},{18,0} };

void LoadRegFromFile() {
	// 先清空原有链表（和科室逻辑完全一样）
	while (active_prrFront != NULL) {
		active_prrTmp = active_prrFront;
		active_prrFront = active_prrFront->next;
		active_prrTmp->next = NULL;
		_free(active_prrTmp, RR);
	}
	active_prrRear = NULL;
	active_prrTmp = NULL;

	FILE* f = NULL;
	// cnt = 文件中记录数量（OpenFile你已有函数）
	int cnt = OpenFile(&f, fRR_Act, sizeof(RR));

	if (cnt == 0) {
		_alloc(active_prrTmp, RR);
		active_prrFront = active_prrTmp;
		active_prrRear = active_prrTmp;
		active_prrTmp = NULL;
		return;
	}

	for (int i = 0; i < cnt; i++) {
		_alloc(active_prrTmp, RR);
		fread(active_prrTmp, sizeof(RR), 1, f);
		if (active_prrFront == NULL)
			active_prrFront = active_prrTmp;
		if (active_prrRear != NULL)
			active_prrRear->next = active_prrTmp;
		active_prrRear = active_prrTmp;
		active_prrTmp = NULL;
	}
	fclose(f);
}
bool SaveRegToFile() {
	FILE* f;
	do {
		f = fopen(fRR_Act, "wb+");
	} while (f == NULL && ScanBoolean("register文件无法打开，是否重试？(y/n)："));

	if (f == NULL) {
		printf("放弃文件保存，所做更改将不被保存. . . \n");
		// 释放链表
		while (active_prrFront != NULL) {
			active_prrTmp = active_prrFront;
			active_prrFront = active_prrFront->next;
			active_prrTmp->next = NULL;
			_free(active_prrTmp, RR);
		}
		active_prrRear = NULL;
		active_prrTmp = NULL;
		sleep(1000);
		return false;
	}

	// 写入并释放链表（和科室保存逻辑完全一致）
	while (active_prrFront != NULL) {
		active_prrTmp = active_prrFront;
		active_prrFront = active_prrFront->next;
		active_prrTmp->next = NULL;
		fwrite(active_prrTmp, sizeof(RR), 1, f);
		_free(active_prrTmp, RR);
	}
	active_prrRear = NULL;
	active_prrTmp = NULL;
	fclose(f);
	return true;
}


static time_t GetTime() {
	time_t currTime_t = getCurrTime();
	tm currtm;
	LocalTime(&currtm, &currTime_t);
	printf("现在是：%02d月%02d日 %02d:%02d\n", currtm.tm_mon + 1, currtm.tm_mday, currtm.tm_hour, currtm.tm_min);
	return currTime_t;
}
static bool checkValidTime(Doctor* doc, time_t regTime) {
	tm realTime;
	time_t start = doc->workTime[0];
	LocalTime(&realTime, &start);
	int s = realTime.tm_hour * 60 + realTime.tm_min;
	time_t end = doc->workTime[1];
	LocalTime(&realTime, &end);
	int e = realTime.tm_hour * 60 + realTime.tm_min;
	LocalTime(&realTime, &regTime);
	int curr = realTime.tm_hour * 60 + realTime.tm_min;
	if (s >= e) {
		if (curr >= s || curr <= e) {
			return true;
		}
	}
	else {
		if (curr >= s && curr <= e) {
			return true;
		}
	}
	return false;
}

static int getFreeDocs(Department* dep, Doctor** ret, time_t regTime) {
	Doctor* tmp[MAX_DOC_CNT];
	int doc_siz = FindAllDocByDepartment(dep, tmp);
	int p = 0;
	for (int i = 0; i < doc_siz; i++) {
		if (checkValidTime(tmp[i], regTime)) {
			ret[p++] = tmp[i];
		}
	}
	return p;
}

static int getAllFreeDocs(Doctor** ret, time_t regTime) {
	Doctor* tmp[MAX_DOC_CNT];
	Department* deps[MAX_DEP_CNT];
	int dep_siz = FindAllDep(deps);
	int tmp_siz = 0;
	int p = 0;
	for (int i = 0; i < dep_siz; i++) {
		tmp_siz = getFreeDocs(deps[i], tmp, regTime);
		for (int j = 0; j < tmp_siz; j++) {
			ret[p++] = tmp[j];
		}
	}
	return p;
}

static bool checkDuplicateReg(short patId, short depId) {
	active_prrTmp = active_prrFront->next;
	while (active_prrTmp != NULL) {
		if (active_prrTmp->patId == patId && active_prrTmp->depId == depId) {
			return true;
		}
		active_prrTmp = active_prrTmp->next;
	}
	return false;
}

// 判断某个小时（0~23）是否在医生工作时间内
static bool isHourInWorkTime(Doctor* doc, int hour) {
	tm startTm, endTm;
	LocalTime(&startTm, &doc->workTime[0]);
	LocalTime(&endTm, &doc->workTime[1]);

	int startHour = startTm.tm_hour;
	int endHour = endTm.tm_hour;
	int startMin = startTm.tm_min;
	int endMin = endTm.tm_min;

	// 跨天情况：例如 20:00 ~ 次日 08:00
	if (startHour > endHour || (startHour == endHour && startMin >= endMin)) {
		// 跨天，有效小时为 [startHour, 23] 和 [0, endHour)
		if (hour >= startHour && hour <= 23) return true;
		if (hour >= 0 && hour < endHour) return true;
		// 边界：如果 hour == endHour，需要检查分钟，但这里只精确到小时，号源是整点，所以 endHour 时刻不包含（因为结束时间之前）
		// 假设号源是整点开始，若结束时间为 08:00，则 08:00 的号不可用，故 hour < endHour 合理
		return false;
	}
	else {
		// 正常情况：有效小时为 [startHour, endHour)
		return (hour >= startHour && hour < endHour);
	}
}

// 统计某医生在某小时（整点时间）的已挂号数量（状态为0或-1）
static int countRRByDocHour(short docId, time_t hourTime) {
	int count = 0;
	RR* tmp = active_prrFront->next;  // 活跃挂号链表（带头节点）
	tm targetTm;
	LocalTime(&targetTm, &hourTime);

	while (tmp != NULL) {
		if (tmp->docId == docId && (tmp->state == 0 || tmp->state == -1)) {
			tm regTm;
			LocalTime(&regTm, &tmp->regTime);
			// 比较年月日时（精确到小时）
			if (regTm.tm_year == targetTm.tm_year &&
				regTm.tm_mon == targetTm.tm_mon &&
				regTm.tm_mday == targetTm.tm_mday &&
				regTm.tm_hour == targetTm.tm_hour) {
				count++;
			}
		}
		tmp = tmp->next;
	}
	return count;
}

static void PrintAllReg(short dep) {
	PRINT_DIV_THICK();
	if (dep != -1) {
		printf("|    %s待处理挂号申请\n", FindDepByID(dep)->name);
	}
	PRINT_DIV_THICK();
	active_prrTmp = active_prrFront;
	while (active_prrTmp != NULL) {
		if (active_prrTmp->depId == dep) {
			PrintRR(active_prrTmp, false);
		}
		active_prrTmp = active_prrTmp->next;
	}
	PRINT_DIV_THICK();
}

static CR* AddCR_doc(short dId, short pId,short rrId) {
	char res[LONG_STR_LENGTH];
	bool needHos = false;
	short MRId = -1;
	ScanText("请输入看病结果：", res, LONG_STR_LENGTH);
	needHos = ScanBoolean("是否建议病人住院？(y/n)");
	CR* ret = NULL;
	ret = AddCR(pId, dId,rrId, res, needHos,getCurrTime());
	if (ret == NULL) {
		printf("看病记录添加失败！\n");
		return NULL;
	}
	printf("看病记录添加成功！\n");
	if (ScanBoolean("是否查看生成的看病记录？(y/n)")) {
		PrintCR(ret, true);
	}
	return ret;
}
static void AddER_doc(short dId, short pId,short CRID) {
	char item[LONG_STR_LENGTH];  // 检查项目
	char result[LONG_STR_LENGTH];// 检查结果

	// 输入检查项目
	ScanText("请输入检查项目：", item, LONG_STR_LENGTH);
	// 输入检查结果
	ScanText("请输入检查结果：", result, LONG_STR_LENGTH);

	// 调用AddER添加检查记录（自动获取时间）
	ER* ret = NULL;
	ret = AddER(pId, dId, item, result, CRID, getCurrTime());

	if (ret == NULL) {
		printf("检查记录添加失败！\n");
		return;
	}
	printf("检查记录添加成功！\n");

	// 询问是否查看生成的记录
	if (ScanBoolean("是否查看生成的检查记录？(y/n)")) {
		PrintER(ret, true);
	}
}
static AR* checkFreeWard(Department* dep,int wardType,
	short dId, short pId, int daysOfAdmit, short CRID) {
	if (dep == NULL) {
		printf("医生所属科室数据损坏！请联系管理员\n");
		return NULL;
	}
	Ward* wards[100];
	int ward_siz = FindAllWardByDepartment(dep, wards);
	AR* ret;
	for (int i = 0; i < ward_siz; i++) {
		if (wards[i]->type == wardType) {
			ret = AdmitPat(wards[i]->id, dId, pId, daysOfAdmit, CRID, getCurrTime());
			if (ret!=NULL) {
				return ret;
			}
		}
	}
	return NULL;
}
static AR* AddAR_doc(short dId, short pId, short CRID) {
	int daysOfAdmit = 0;
	int wardType = ScanOption("请输入病房类型（0-普通病房 1-ICU 2-隔离病房）：", '0', '2') - '0';
	Doctor* doc = FindDocByID(dId);
	Patient* pat = FindPat(pId);
	if (pat == NULL) { printf("没找到该病人！\n"); return NULL; }
	if (pat->wardID != -1) { printf("该病人已在别的病房住院中！\n"); return NULL; }
	Department* dep = FindDepByID(doc->departmentID);
	do {
		ScanInt("请输入拟住院天数：", &daysOfAdmit);
	} while (daysOfAdmit < 0 && printf("输入不合法！请重新输入，拟住院天数必须大于等于0\n"));
	AR* ret = checkFreeWard(dep, wardType, dId, pId, daysOfAdmit, CRID);
	if (ret == NULL) { printf("您所在科室已没有该类型空闲病房！\n"); printf("住院记录添加失败！\n"); return NULL; }
	
	
	if (ret == NULL) {
		printf("住院记录添加失败！\n");
		return NULL;
	}
	printf("住院记录添加成功！\n");

	// 询问是否查看生成的记录
	if (ScanBoolean("是否查看生成的住院记录？(y/n)")) {
		PrintAR(ret, true);
	}
	return ret;
}

static void CheckRegExpired(bool silent) {
	active_prrTmp = active_prrFront->next;
	while (active_prrTmp != NULL) {
		//正在处理的禁止删除
		if (active_prrTmp->state == -1) {
			active_prrTmp = active_prrTmp->next;
			continue;
		}
		RR* next = active_prrTmp->next;
		//一小时后当前节点过期
		if (difftime(getCurrTime(), active_prrTmp->regTime ) > 3600) {
			//将当前记录标记为过期放到归档列表里
			AddRR(active_prrTmp->patId, active_prrTmp->docId, 2, active_prrTmp->regTime, active_prrTmp->recTime);
			if(!silent)printf("已自动清理过期挂号记录（ID：%04d，患者ID：%04d）\n", active_prrTmp->id, active_prrTmp->patId);
			//在当前队列移除过期记录
			DeleteReg(active_prrTmp);
		}
		else {
			//队列最前记录未过期，直接break
			break;
		}
		active_prrTmp = next;
	}
	active_prrTmp = NULL;
}

RR* AddReg(short pID, short dID,short depID, time_t regTime, time_t recTim, bool manual) {
	RR* prrCurr = NULL;
	_alloc(prrCurr, RR);

	// 获取可用ID
	prrCurr->id = GetGlobalValidRRId();
	if (prrCurr->id == -1) {
		printf("该系统当前已无法继续挂号！如有疑问，请联系管理员！\n");
		_free(prrCurr, RR);
		prrCurr = NULL;
		return NULL;
	}

	// 患者ID赋值 + 校验
	prrCurr->patId = pID;
	if (FindPat(prrCurr->patId) == NULL) {
		printf("找不到患者%04d！\n", prrCurr->patId);
		_free(prrCurr, RR);
		prrCurr = NULL;
		return NULL;
	}

	if (FindDocByID(dID) == NULL) {
		printf("找不到医生！请检查输入\n");
		_free(prrCurr, RR);
		prrCurr = NULL;
		return NULL;
	}
	prrCurr->docId = dID;

	if (FindDepByID(depID) == NULL) {
		printf("找不到科室！请检查输入\n");
		_free(prrCurr, RR);
		prrCurr = NULL;
		return NULL;
	}
	prrCurr->depId = depID;

	// 状态、预约时间
	prrCurr->state = 0;
	prrCurr->regTime = regTime;

	// 记录时间（手动/自动）
	if (manual)
		prrCurr->recTime = recTim;
	else
		prrCurr->recTime = getCurrTime();

	if (active_prrFront == NULL) {
		active_prrFront = prrCurr;
		active_prrRear = prrCurr;
	}
	else {
		RR* tmp = active_prrFront;
		RR* prev = NULL;
		while (tmp != NULL && tmp->regTime <= prrCurr->regTime) {
			prev = tmp;
			tmp = tmp->next;
		}
		if (tmp == NULL) {
			active_prrRear->next = prrCurr;
			active_prrRear = active_prrRear->next;
		}
		else if (prev == NULL) {
			prrCurr->next = active_prrFront;
			active_prrFront = prrCurr;
		}
		else {
			prev->next = prrCurr;
			prrCurr->next = tmp;
		}
	}
	return prrCurr;
}

RR* FindActiveRRByPat(short patID) {
	CheckRegExpired(true);//先更新一下记录状态
	RR* tmp = active_prrFront->next;  // 跳过头节点
	while (tmp != NULL) {
		if (tmp->patId == patID) {
			// 状态为0（未就诊）或-1（就诊中）视为活跃
			if (tmp->state == 0 || tmp->state == -1) {
				return tmp;
			}
		}
		tmp = tmp->next;
	}
	return NULL;
}

// 传入要删除的挂号节点 RR*
bool DeleteReg(RR* node) {
	// 空节点直接返回
	if (node == NULL) {
		printf("测试信息：如果看到这条，说明DeleteReg出问题了，查一下哪里有bug\n");
		return false;
	}

	// 找到要删除节点的前一个节点
	active_prrTmp = active_prrFront;

	while (active_prrTmp->next != NULL && active_prrTmp->next != node) {
		active_prrTmp = active_prrTmp->next;
	}
	if (active_prrTmp->next == NULL) {
		printf("测试信息：如果看到这条，说明DeleteReg出问题了，查一下哪里有bug\n");
		return false;
	}
	// 移除节点
	active_prrTmp->next = node->next;
	// 如果删的是尾节点，更新尾指针
	if(active_prrTmp->next==NULL)active_prrRear = active_prrTmp;

	// 释放内存
	_free(node, RR);

	node = NULL;
	active_prrTmp = NULL;

	return true;
}

static void AddRec(RR** currReg,CR** currCR,MR** currMR,AR** currAR,Doctor** currDoc,Patient** currPat) {
	char op;
	if ((*currReg)->state != -1) {
		printf("检测到当前病人暂无看病记录，请先填写！\n");
		*currCR = AddCR_doc((*currDoc)->id, (*currPat)->id, (*currReg)->id);
		(*currReg)->state = -1;
	}
	while (1) {
		PRINT_DIV_THICK();
		printf("|   1.添加检查记录\n");
		printf("|   2.查看该病人所有检查记录\n");
		printf("|   3.开具处方/修改已有处方\n");
		printf("|   4.提交住院申请\n");
		printf("|   0.返回上一级\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '4');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		switch (op) {
		case  '1':
			AddER_doc((*currDoc)->id, (*currPat)->id, (*currCR)->id);
			_pause();
			break;
		case '2':
			PrintERByCR(*currCR);
			_pause();
			break;
		case '3':
			if (*currMR != NULL) {
				printf("病人已有处方！不得重复开具处方\n");
				_pause();
				break;
			}
			*currMR = createPrescription(*currDoc, *currPat, *currCR);
			_pause();
			break;
		case '4':
			if (*currAR != NULL) {
				printf("病人已有入院记录！不得重复入院\n");
				_pause();
				break;
			}
			*currAR = AddAR_doc((*currDoc)->id, (*currPat)->id, (*currCR)->id);
			_pause();
			break;
		case '0':
			if (ScanBoolean("是否确定返回上一级？(y/n)")) {
				op = -52;
			}
			break;
		default:
			break;
		}
		if (op == -52) {
			sleep(500);
			clear();
			break;
		}
	}
}

static void HandleReg(RR* currReg,Doctor* currDoc) {
	Patient* currPat = NULL;
	CR* currCR = NULL;
	MR* currMR = NULL;
	AR* currAR = NULL;
	char op;
	char recOp;
	currPat = FindPat(currReg->patId);
	RR* completeRR = NULL;
	//诊疗中，恢复数据
	if (currReg->state == -1) {
		currCR = FindCRByRR(currReg);
		currMR = FindMRByCR(currCR);
		currAR = FindARByCR(currCR);
	}
	while (1) {
		clear();
		PRINT_DIV_THICK();
		printf("|    ---===诊疗中===---\n");
		printf("|     当前病人：%s\n", currPat->name);
		PRINT_DIV_THICK();
		printf("|\n");
		printf("|   1.查看当前病人信息\n");
		printf("|   2.添加诊断记录\n");
		printf("|   3.完成就诊\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择操作：", '0', '3');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		switch (op) {
		case '1':
			PrintPatInfo(currPat, true);
			_pause();
			break;
		case '2':
			AddRec(&currReg, &currCR, &currMR, &currAR, &currDoc, &currPat);
			break;
		case '3':
			PRINT_DIV_THICK();
			printf("以下为此次问诊的全部记录：\n");
			PRINT_DIV_THICK();
			PrintCR(currCR, false);
			PrintERByCR(currCR);
			PrintMR(currMR, false);
			PrintAR(currAR, false);
			PRINT_DIV_THICK();
			if (!ScanBoolean("确定要完成就诊吗？(y/n)"))break;
			//把currReg从当前队列中移除并标记为1（已处理）放到文件里
			completeRR = AddRR(currReg->patId, currReg->docId, 1, currReg->regTime, getCurrTime());
			if (completeRR == NULL) {
				printf("挂号记录归档失败！无法完成就诊\n");
				break;
			}
			currCR->RRId = completeRR->id;
			DeleteReg(currReg);
			printf("已完成就诊！\n");
			op = -52;
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)")) {
				op = -52;
			}
			break;
		default:
			break;
		}
		if (op == -52) {
			SaveRegToFile();
			LoadRegFromFile();
			sleep(500);
			clear();
			break;
		}
	}
	
}

void Register_doc(short docID) {
	clear();
	char op;
	Doctor* currDoc = FindDocByID(docID);
	bool isWorking = true;
	RR* currReg = NULL;
	while (1) {
		CheckRegExpired(false);
		//重置状态
		isWorking = false;
		PRINT_DIV_THICK();
		printf("|   ");
		if (!checkValidTime(currDoc,GetTime())) {
			isWorking = true;
		}
		PRINT_DIV_THICK();
		currReg = active_prrFront;
		while (currReg != NULL && currReg->docId != currDoc->id) {
			currReg = currReg->next;
		}
		if (currReg == NULL) {
			printf("|    您暂无挂号申请\n");
		}
		else {
			printf("|    下一个待处理挂号申请为：\n");
			PrintRR(currReg, true);
		}
		active_prrTmp = NULL;
		printf("|\n");
		printf("|   1.查看您的待处理挂号申请\n");
		printf("|   2.处理您的当前挂号申请\n");
		printf("|   0.退出\n");
		printf("|\n");
		PRINT_DIV_THICK();
		op = ScanOption("请选择进入：", '0', '2');
		if (op != '0')if (printf("确定进入选项%c吗？", op) && !ScanBoolean("(y/n)")) { sleep(500); clear(); continue; }
		printf("\n");
		switch (op)
		{
		case '1':
			PrintAllReg(currDoc->departmentID);
			_pause();
			break;
		case '2':
			if (currReg == NULL) {
				printf("无待处理的挂号申请！\n");
				_pause();
				break;
			}
			if (isWorking) {
				printf("现在非您的坐诊时间！为杜绝违规接诊现象，禁止您处理当前挂号申请！\n如需要更改您的坐诊时间，请联系管理员\n");
				_pause();
				break;
			}
			HandleReg(currReg, currDoc);
			break;
		case '0':
			if (ScanBoolean("确定退出吗？(y/n)：")) op = -52;
			break;
		default:
			break;
		}
		
		if (op == -52)
		{
			SaveRecordToFile();
			SaveRegToFile();
			LoadRecordFromFile();
			LoadRegFromFile();
			sleep(500);
			clear();
			break;
		}

		sleep(500);
		clear();
	}
}

bool Register_pat(short patID) {
	clear();
	//检查是否已有活跃挂号记录
	RR* activeRR = FindActiveRRByPat(patID);
	if (activeRR != NULL) {
		PRINT_DIV_THICK();
		printf("|    您已经有一个活跃的挂号记录！\n");
		PrintRR(activeRR, false);
		PRINT_DIV_THICK();
		//当前挂号医生正在处理，禁止删除
		if (activeRR->state == -1) {
			printf("保留原挂号，本次挂号操作已取消。\n");
			_pause();
			return false;
		}
		if (ScanBoolean("是否取消该挂号并重新挂号？(y/n)")) {
			// 将原挂号记录归档，状态设为2（已取消）
			RR* cancelled = AddRR(activeRR->patId, activeRR->docId, 2,
				activeRR->regTime, getCurrTime());
			if (cancelled != NULL) {
				printf("已成功取消原挂号，请重新挂号。\n");
				Money refund = registerMoney;
				char desc[LONG_STR_LENGTH];
				sprintf(desc, "取消挂号退款，原挂号ID:%04d", activeRR->id);
				AddTransaction(TRANS_EXPENSE, SUB_REGISTER, refund, desc);
				currHospitalMoney -= refund;
				printf("已退还挂号费："); PrintMoney(refund); printf("\n");
				DeleteReg(activeRR);   // 从活跃链表中删除
				_pause();
			}
			else {
				printf("取消挂号失败，请稍后重试。\n");
				_pause();
				return false;
			}
		}
		else {
			printf("保留原挂号，本次挂号操作已取消。\n");
			_pause();
			return false;
		}
	}

	Department* currDep[10];
	int depSiz = FindAllDep(currDep);
	char depOp;
	Doctor* freeDocs[MAX_DOC_CNT];
	int docSiz = 0;
	short selectedDocId = -1;
	int selectedHour = -1;
	time_t regTime = 0;
	tm regTm;

	// 1. 选择科室
	while (1) {
		clear();
		PRINT_DIV_THICK();
		printf("|   科室列表\n");
		PRINT_DIV_THICK();
		for (int i = 0; i < depSiz; i++) {
			printf("|   %d.%s\n", i+1, currDep[i]->name);
		}
		printf("|   0.退出挂号\n");
		PRINT_DIV_THICK();
		depOp = ScanOption("请选择挂号科室：", '0', depSiz + '0');
		if (depOp == '0') {
			if (ScanBoolean("是否确定退出挂号？(y/n)\n")) return false;
			continue;
		}
		break;
	}
	Department* selectedDep = currDep[depOp - '1'];

	// 2. 列出该科室所有医生
	clear();
	PRINT_DIV_THICK();
	printf("|   %s 医生列表\n", selectedDep->name);
	PRINT_DIV_THICK();
	docSiz = FindAllDocByDepartment(selectedDep, freeDocs);
	if (docSiz == 0) {
		printf("|   该科室暂无医生，无法挂号！\n");
		_pause();
		return false;
	}
	for (int i = 0; i < docSiz; i++) {
		printf("%d. %s (ID:%04d)  职称：%s\n", i + 1, freeDocs[i]->name, freeDocs[i]->id, freeDocs[i]->duty);
	}
	PRINT_DIV_THICK();
	int choice = ScanOption("请选择医生编号：", '1', '0' + docSiz) - '1';
	selectedDocId = freeDocs[choice]->id;
	Doctor* selectedDoc = freeDocs[choice];

	// 3. 展示可挂号小时及剩余号源
	clear();
	PRINT_DIV_THICK();
	printf("|   医生 %s 今日可挂号时段\n", selectedDoc->name);
	PRINT_DIV_THICK();

	// 获取当前系统日期的时间戳（0时0分）
	time_t todayBase = getCurrTime();
	tm todayTm;
	LocalTime(&todayTm, &todayBase);
	todayTm.tm_hour = 0;
	todayTm.tm_min = 0;
	todayTm.tm_sec = 0;
	time_t dayStart = mktime(&todayTm);

	// 当前小时数（用于过滤已过期的小时）
	time_t now = time(NULL);
	tm nowTm;
	LocalTime(&nowTm, &now);
	int currentHour = nowTm.tm_hour;

	bool hasAvailable = false;
	for (int h = 0; h < 24; h++) {
		if (!isHourInWorkTime(selectedDoc, h)) continue;
		// 预约时间必须晚于当前时间（若为今天且小时已过则跳过）
		if (todayTm.tm_year == nowTm.tm_year &&
			todayTm.tm_mon == nowTm.tm_mon &&
			todayTm.tm_mday == nowTm.tm_mday) {
			if (h < currentHour) continue;   // 当天已过的小时不可选
		}

		time_t hourTime = dayStart + h * 3600;
		int used = countRRByDocHour(selectedDocId, hourTime);
		int left = SLOTS_PER_HOUR - used;
		if (left > 0) {
			printf("|   %02d:00  剩余号源：%d\n", h, left);
			hasAvailable = true;
		}
	}
	if (!hasAvailable) {
		printf("|   今日无可挂号时段，请改日再来！\n");
		PRINT_DIV_THICK();
		_pause();
		return false;
	}
	PRINT_DIV_THICK();

	// 4. 输入小时并验证
	while (1) {
		ScanInt("请输入预约的小时（0~23）：", &selectedHour);
		if (selectedHour < 0 || selectedHour > 23) {
			printf("小时不合法，请重新输入！\n");
			continue;
		}
		// 检查是否在工作时间
		if (!isHourInWorkTime(selectedDoc, selectedHour)) {
			printf("该小时不在医生工作时间内，请重新选择！\n");
			continue;
		}
		// 检查是否晚于当前时间
		if (todayTm.tm_year == nowTm.tm_year &&
			todayTm.tm_mon == nowTm.tm_mon &&
			todayTm.tm_mday == nowTm.tm_mday) {
			if (selectedHour < currentHour) {
				printf("该小时已过，请选择未来的时间！\n");
				continue;
			}
		}

		time_t hourTime = dayStart + selectedHour * 3600;
		int used = countRRByDocHour(selectedDocId, hourTime);
		if (used >= SLOTS_PER_HOUR) {
			printf("该时段号源已满，请选择其他小时！\n");
			continue;
		}
		break;
	}

	// 5. 生成挂号记录
	regTime = dayStart + selectedHour * 3600;
	LocalTime(&regTm, &regTime);

	// 检查是否已有同一科室的有效挂号（避免重复）
	if (checkDuplicateReg(patID, selectedDep->id)) {
		printf("您已有该科室的有效挂号，请勿重复挂号！\n");
		_pause();
		return false;
	}

	RR* regRecord = AddReg(patID, selectedDocId, selectedDep->id, regTime, getCurrTime(), false);
	if (regRecord == NULL) {
		printf("挂号失败！\n");
		return false;
	}

	// 6. 缴费
	payRR(regRecord);
	printf("挂号成功！请在 %d月%d日 %02d:00 前半小时到达医院就诊。\n",
		regTm.tm_mon + 1, regTm.tm_mday, selectedHour);
	printf("注意：若超过预约时间一小时未就诊，号源将自动取消！\n");
	_pause();
	SaveRegToFile();
	LoadRegFromFile();
	return true;
}

//旧版
//bool Register_pat(short patID) {
//	clear();
//	Department* currDep[10];
//	int depSiz = FindAllDep(currDep);
//	char depOp;
//	Doctor* freeDocs[MAX_DOC_CNT];
//	int docSiz = -1;
//	time_t inputTime = 0;
//	RR* regRecord = NULL;
//	short docId = 0;
//	tm regTm;
//	while (1) {
//		docSiz = 0;
//		regRecord = NULL;
//		docId = 0;
//
//		do {
//			clear();
//			PRINT_DIV_THICK();
//			printf("|   科室列表\n");
//			PRINT_DIV_THICK();
//			for (int i = 1; i < depSiz; i++) {
//				printf("|   %d.%s\n", i, currDep[i]->name);
//			}
//			printf("|   0.退出挂号\n");
//			PRINT_DIV_THICK();
//			depOp = ScanOption("请选择挂号科室：", '0', depSiz - 1 + '0');
//			if (depOp == '0') {
//				if (ScanBoolean("是否确定退出挂号？\n")) {
//					break;
//				}
//				continue;
//			}
//			inputTime = ScanTime("请输入就诊时间：");
//			if (checkDuplicateReg(patID, currDep[depOp - '0']->id)) {
//				printf("您已有该科室的有效挂号，请勿重复挂号！\n");
//				_pause();
//				return false;
//			}
//			docSiz = getFreeDocs(currDep[depOp - '0'], freeDocs, inputTime);
//
//		} while (docSiz == 0 && ScanBoolean("该科室当前时段无空闲医生！是否重新挂号？(y/n)"));
//		if (docSiz == 0) {
//			printf("挂号失败！\n");
//			_pause();
//			break;
//		}
//		LocalTime(&regTm, &inputTime);
//		if (inputTime <= getCurrTime()) {
//			printf("提示：检测到您输入的就诊时间晚于当前时间，您将于次日就诊！\n");
//			if (regTm.tm_mday + 1 > 31)regTm.tm_mon += 1, regTm.tm_mday = 1;
//			else regTm.tm_mday += 1;
//		}
//		inputTime = mktime(&regTm);
//		PRINT_DIV_THICK();
//		if (docSiz != 0) {
//			//展示所有医生
//			for (int i = 0; i < docSiz; i++) {
//				printf("%d.%s(ID:%04d)\t职称：%s\n", i + 1, freeDocs[i]->name, freeDocs[i]->id, freeDocs[i]->duty);
//			}
//			docId = freeDocs[ScanOption("请选择挂号医生：", '1', docSiz + '0') - '1']->id;
//			regRecord = AddReg(patID, docId, currDep[depOp - '0']->id, inputTime, getCurrTime(), false);
//			if (regRecord == NULL) {
//				printf("挂号失败！\n");
//				break;
//			}
//			payRR(regRecord);
//			printf("挂号成功！请在就诊时间（%d月%d日 %02d:%02d）前至少半个小时前来医院就诊\n注意：如果您在就诊时间一小时后仍未就诊，系统将取消您的挂号！\n",
//				regTm.tm_mon + 1, regTm.tm_mday, regTm.tm_hour, regTm.tm_min);
//			_pause();
//			SaveRegToFile();
//			LoadRegFromFile();
//			return true;
//		}
//
//		sleep(500);
//		clear();
//	}
//
//	SaveRegToFile();
//	LoadRegFromFile();
//	return false;
//}
