#include "record.h"

RR* prrFront = NULL;
RR* prrRear = NULL;
RR* prrTmp = NULL;

CR* pcrFront = NULL;
CR* pcrRear = NULL;
CR* pcrTmp = NULL;

ER* perFront = NULL;
ER* perRear = NULL;
ER* perTmp = NULL;

AR* parFront = NULL;
AR* parRear = NULL;
AR* parTmp = NULL;

DR* pdrFront = NULL;
DR* pdrRear = NULL;
DR* pdrTmp = NULL;

MR* pmrFront = NULL;
MR* pmrRear = NULL;
MR* pmrTmp = NULL;

const char* fRR = "rr.txt";
const char* fCR = "cr.txt";
const char* fER = "er.txt";
const char* fAR = "ar.txt";
const char* fDR = "dr.txt";
const char* fMR = "mr.txt";

static void LoadRR() {
	while (prrFront != NULL) {
		prrTmp = prrFront;
		prrFront = prrFront->next;
		_free(prrTmp, RR);
	}
	prrRear = NULL;
	prrTmp = NULL;

	_alloc(prrFront, RR);
	memset(prrFront, 0, sizeof(RR));
	prrFront->id = -1;
	prrRear = prrFront;

	FILE* f = fopen(fRR, "r");
	if (f == NULL) {
		printf("挂号记录文本文件 %s 不存在，将使用空列表。\n", fRR);
		return;
	}

	char line[1024];
	while (fgets(line, sizeof(line), f)) {
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(prrTmp, RR);
		memset(prrTmp, 0, sizeof(RR));

		long long regTimeTemp, recTimeTemp;
		int fields = sscanf(line, "%hd\t%hd\t%hd\t%hd\t%lld\t%d\t%lld",
			&prrTmp->id,
			&prrTmp->patId,
			&prrTmp->docId,
			&prrTmp->depId,
			&regTimeTemp,
			&prrTmp->state,
			&recTimeTemp);

		if (fields != 7) {
			printf("警告：挂号记录文件格式错误，跳过一行。\n");
			_free(prrTmp, RR);
			continue;
		}

		prrTmp->regTime = (time_t)regTimeTemp;
		prrTmp->recTime = (time_t)recTimeTemp;
		prrTmp->next = NULL;

		prrRear->next = prrTmp;
		prrRear = prrTmp;
	}
	fclose(f);
	prrTmp = NULL;
}

static bool SaveRR() {
	FILE* f = fopen(fRR, "w");
	if (f == NULL) {
		printf("无法保存挂号记录文件 %s！\n", fRR);
		return false;
	}

	RR* cur = prrFront->next;
	while (cur != NULL) {
		fprintf(f, "%hd\t%hd\t%hd\t%hd\t%lld\t%d\t%lld\n",
			cur->id,
			cur->patId,
			cur->docId,
			cur->depId,
			(long long)cur->regTime,
			cur->state,
			(long long)cur->recTime);
		cur = cur->next;
	}
	fclose(f);
	return true;
}
static void LoadCR() {
	while (pcrFront != NULL) {
		pcrTmp = pcrFront;
		pcrFront = pcrFront->next;
		_free(pcrTmp, CR);
	}
	pcrRear = NULL;
	pcrTmp = NULL;

	_alloc(pcrFront, CR);
	memset(pcrFront, 0, sizeof(CR));
	pcrFront->id = -1;
	pcrRear = pcrFront;

	FILE* f = fopen(fCR, "r");
	if (f == NULL) {
		printf("会诊记录文本文件 %s 不存在。\n", fCR);
		return;
	}

	char line[2048];
	while (fgets(line, sizeof(line), f)) {
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(pcrTmp, CR);
		memset(pcrTmp, 0, sizeof(CR));

		long long recTimeTemp;
		int needHosInt;
		int fields = sscanf(line, "%hd\t%hd\t%hd\t%hd\t%[^\t]\t%d\t%hd\t%lld",
			&pcrTmp->id,
			&pcrTmp->patId,
			&pcrTmp->docId,
			&pcrTmp->depId,
			pcrTmp->result,
			&needHosInt,
			&pcrTmp->RRId,
			&recTimeTemp);

		if (fields != 8) {
			printf("警告：会诊记录文件格式错误，跳过一行。\n");
			_free(pcrTmp, CR);
			continue;
		}

		pcrTmp->needHos = (needHosInt != 0);
		pcrTmp->recTime = (time_t)recTimeTemp;
		pcrTmp->next = NULL;

		pcrRear->next = pcrTmp;
		pcrRear = pcrTmp;
	}
	fclose(f);
	pcrTmp = NULL;
}

static bool SaveCR() {
	FILE* f = fopen(fCR, "w");
	if (f == NULL) {
		printf("无法保存会诊记录文件！\n");
		return false;
	}

	CR* cur = pcrFront->next;
	while (cur != NULL) {
		fprintf(f, "%hd\t%hd\t%hd\t%hd\t%s\t%d\t%hd\t%lld\n",
			cur->id,
			cur->patId,
			cur->docId,
			cur->depId,
			cur->result,
			cur->needHos ? 1 : 0,
			cur->RRId,
			(long long)cur->recTime);
		cur = cur->next;
	}
	fclose(f);
	return true;
}
static void LoadER() {
	while (perFront != NULL) {
		perTmp = perFront;
		perFront = perFront->next;
		_free(perTmp, ER);
	}
	perRear = NULL;
	perTmp = NULL;

	_alloc(perFront, ER);
	memset(perFront, 0, sizeof(ER));
	perFront->id = -1;
	perRear = perFront;

	FILE* f = fopen(fER, "r");
	if (f == NULL) {
		printf("检查记录文本文件 %s 不存在。\n", fER);
		return;
	}

	char line[2048];
	while (fgets(line, sizeof(line), f)) {
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(perTmp, ER);
		memset(perTmp, 0, sizeof(ER));

		long long recTimeTemp;
		int fields = sscanf(line, "%hd\t%hd\t%hd\t%hd\t%[^\t]\t%[^\t]\t%hd\t%lld",
			&perTmp->id,
			&perTmp->patId,
			&perTmp->docId,
			&perTmp->depId,
			perTmp->item,
			perTmp->result,
			&perTmp->CRId,
			&recTimeTemp);

		if (fields != 8) {
			printf("警告：检查记录文件格式错误，跳过一行。\n");
			_free(perTmp, ER);
			continue;
		}

		perTmp->recTime = (time_t)recTimeTemp;
		perTmp->next = NULL;

		perRear->next = perTmp;
		perRear = perTmp;
	}
	fclose(f);
	perTmp = NULL;
}

static bool SaveER() {
	FILE* f = fopen(fER, "w");
	if (f == NULL) {
		printf("无法保存检查记录文件！\n");
		return false;
	}

	ER* cur = perFront->next;
	while (cur != NULL) {
		fprintf(f, "%hd\t%hd\t%hd\t%hd\t%s\t%s\t%hd\t%lld\n",
			cur->id,
			cur->patId,
			cur->docId,
			cur->depId,
			cur->item,
			cur->result,
			cur->CRId,
			(long long)cur->recTime);
		cur = cur->next;
	}
	fclose(f);
	return true;
}
static void LoadAR() {
	while (parFront != NULL) {
		parTmp = parFront;
		parFront = parFront->next;
		_free(parTmp, AR);
	}
	parRear = NULL;
	parTmp = NULL;

	_alloc(parFront, AR);
	memset(parFront, 0, sizeof(AR));
	parFront->id = -1;
	parRear = parFront;

	FILE* f = fopen(fAR, "r");
	if (f == NULL) {
		printf("入院记录文本文件 %s 不存在。\n", fAR);
		return;
	}

	char line[1024];
	while (fgets(line, sizeof(line), f)) {
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(parTmp, AR);
		memset(parTmp, 0, sizeof(AR));

		long long recTimeTemp;
		int fields = sscanf(line, "%hd\t%hd\t%hd\t%hd\t%hd\t%d\t%hd\t%lld",
			&parTmp->id,
			&parTmp->patId,
			&parTmp->docId,
			&parTmp->depId,
			&parTmp->wardId,
			&parTmp->daysOfAdmit,
			&parTmp->CRId,
			&recTimeTemp);

		if (fields != 8) {
			printf("警告：入院记录文件格式错误，跳过一行。\n");
			_free(parTmp, AR);
			continue;
		}

		parTmp->recTime = (time_t)recTimeTemp;
		parTmp->next = NULL;

		parRear->next = parTmp;
		parRear = parTmp;
	}
	fclose(f);
	parTmp = NULL;
}

static bool SaveAR() {
	FILE* f = fopen(fAR, "w");
	if (f == NULL) {
		printf("无法保存入院记录文件！\n");
		return false;
	}

	AR* cur = parFront->next;
	while (cur != NULL) {
		fprintf(f, "%hd\t%hd\t%hd\t%hd\t%hd\t%d\t%hd\t%lld\n",
			cur->id,
			cur->patId,
			cur->docId,
			cur->depId,
			cur->wardId,
			cur->daysOfAdmit,
			cur->CRId,
			(long long)cur->recTime);
		cur = cur->next;
	}
	fclose(f);
	return true;
}
static void LoadDR() {
	while (pdrFront != NULL) {
		pdrTmp = pdrFront;
		pdrFront = pdrFront->next;
		_free(pdrTmp, DR);
	}
	pdrRear = NULL;
	pdrTmp = NULL;

	_alloc(pdrFront, DR);
	memset(pdrFront, 0, sizeof(DR));
	pdrFront->id = -1;
	pdrRear = pdrFront;

	FILE* f = fopen(fDR, "r");
	if (f == NULL) {
		printf("出院记录文本文件 %s 不存在。\n", fDR);
		return;
	}

	char line[1024];
	while (fgets(line, sizeof(line), f)) {
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(pdrTmp, DR);
		memset(pdrTmp, 0, sizeof(DR));

		long long recTimeTemp;
		int fields = sscanf(line, "%hd\t%hd\t%hd\t%hd\t%hd\t%lld",
			&pdrTmp->id,
			&pdrTmp->patId,
			&pdrTmp->docId,
			&pdrTmp->depId,
			&pdrTmp->wardId,
			&recTimeTemp);

		if (fields != 6) {
			printf("警告：出院记录文件格式错误，跳过一行。\n");
			_free(pdrTmp, DR);
			continue;
		}

		pdrTmp->recTime = (time_t)recTimeTemp;
		pdrTmp->next = NULL;

		pdrRear->next = pdrTmp;
		pdrRear = pdrTmp;
	}
	fclose(f);
	pdrTmp = NULL;
}

static bool SaveDR() {
	FILE* f = fopen(fDR, "w");
	if (f == NULL) {
		printf("无法保存出院记录文件！\n");
		return false;
	}

	DR* cur = pdrFront->next;
	while (cur != NULL) {
		fprintf(f, "%hd\t%hd\t%hd\t%hd\t%hd\t%lld\n",
			cur->id,
			cur->patId,
			cur->docId,
			cur->depId,
			cur->wardId,
			(long long)cur->recTime);
		cur = cur->next;
	}
	fclose(f);
	return true;
}
static void LoadMR() {
	while (pmrFront != NULL) {
		pmrTmp = pmrFront;
		pmrFront = pmrFront->next;
		_free(pmrTmp, MR);
	}
	pmrRear = NULL;
	pmrTmp = NULL;

	_alloc(pmrFront, MR);
	memset(pmrFront, 0, sizeof(MR));
	pmrFront->id = -1;
	pmrRear = pmrFront;

	FILE* f = fopen(fMR, "r");
	if (f == NULL) {
		printf("药品记录文本文件 %s 不存在。\n", fMR);
		return;
	}

	char line[4096];
	while (fgets(line, sizeof(line), f)) {
		line[strcspn(line, "\n")] = '\0';
		if (strlen(line) == 0) continue;

		_alloc(pmrTmp, MR);
		memset(pmrTmp, 0, sizeof(MR));

		long long recTimeTemp;
		int fields = sscanf(line, "%hd\t%hd\t%hd\t%d\t%hd\t%d\t%lld",
			&pmrTmp->id,
			&pmrTmp->patId,
			&pmrTmp->docId,
			&pmrTmp->medCnt,
			&pmrTmp->CRId,
			&pmrTmp->payed,
			&recTimeTemp);

		if (fields != 7) {
			printf("警告：药品记录文件格式错误，跳过一行。\n");
			_free(pmrTmp, MR);
			continue;
		}

		pmrTmp->recTime = (time_t)recTimeTemp;

		// 查找后续两个数组字段（以制表符分隔）
		char* ptr = line;
		for (int i = 0; i < 7; i++) {
			ptr = strchr(ptr, '\t');
			if (!ptr) break;
			ptr++;
		}
		if (ptr) {
			// 保存 ptr 起始位置，用于解析第二个数组
			char* medListStr = ptr;
			// 查找制表符分隔两个数组
			char* tabPos = strchr(ptr, '\t');
			if (tabPos) {
				*tabPos = '\0'; // 临时截断第一个数组字符串
				char* medCntStr = tabPos + 1; // 第二个数组起始

				// 解析 medList
				char* token = strtok(medListStr, ",");
				for (int i = 0; i < pmrTmp->medCnt && token; i++) {
					pmrTmp->medList[i] = (short)atoi(token);
					token = strtok(NULL, ",");
				}

				// 解析 medCntList
				token = strtok(medCntStr, ",");
				for (int i = 0; i < pmrTmp->medCnt && token; i++) {
					pmrTmp->medCntList[i] = atoi(token);
					token = strtok(NULL, ",");
				}
			}
			else {
				// 没有制表符，只有 medList（理论上不可能，但容错）
				char* token = strtok(ptr, ",");
				for (int i = 0; i < pmrTmp->medCnt && token; i++) {
					pmrTmp->medList[i] = (short)atoi(token);
					token = strtok(NULL, ",");
				}
			}
		}

		pmrTmp->next = NULL;
		pmrRear->next = pmrTmp;
		pmrRear = pmrTmp;
	}
	fclose(f);
	pmrTmp = NULL;
}

static bool SaveMR() {
	FILE* f = fopen(fMR, "w");
	if (f == NULL) {
		printf("无法保存药品记录文件！\n");
		return false;
	}

	MR* cur = pmrFront->next;
	while (cur != NULL) {
		fprintf(f, "%hd\t%hd\t%hd\t%d\t%hd\t%d\t%lld",
			cur->id,
			cur->patId,
			cur->docId,
			cur->medCnt,
			cur->CRId,
			cur->payed,
			(long long)cur->recTime);
		// 输出 medList
		fprintf(f, "\t");
		for (int i = 0; i < cur->medCnt; i++) {
			fprintf(f, "%s%hd", (i == 0 ? "" : ","), cur->medList[i]);
		}
		// 输出 medCntList
		fprintf(f, "\t");
		for (int i = 0; i < cur->medCnt; i++) {
			fprintf(f, "%s%d", (i == 0 ? "" : ","), cur->medCntList[i]);
		}
		fprintf(f, "\n");
		cur = cur->next;
	}
	fclose(f);
	return true;
}

void LoadRecordFromFile() {
	LoadRR();LoadCR();LoadER(); LoadAR(); LoadDR(); LoadMR();
}
bool SaveRecordToFile() {
	if (!SaveRR()) return false;
	if (!SaveCR()) return false;
	if (!SaveER()) return false;
	if (!SaveAR()) return false;
	if (!SaveDR()) return false;
	if (!SaveMR()) return false;
	return true;
}
static void PrintRecTime(time_t time) {
	tm pRecTm;
	LocalTime(&pRecTm, &time);
	printf("|   记录时间：%02d月%02d日 %02d:%02d\n", pRecTm.tm_mon + 1, pRecTm.tm_mday, pRecTm.tm_hour, pRecTm.tm_min);
}
short GetGlobalValidRRId() {
	for (short i = 1; i <= 9999; i++) {
		// 检查活跃链表
		RR* tmp = active_prrFront->next;
		while (tmp && tmp->id != i) tmp = tmp->next;
		if (tmp) continue;
		// 检查归档链表
		tmp = prrFront->next;
		while (tmp && tmp->id != i) tmp = tmp->next;
		if (!tmp) return i;
	}
	return -1;
}

RR* AddRR(short pID, short dID, int RegisterState, time_t regTime, time_t recTim) {
	_alloc(prrTmp, RR);

	prrTmp->id = GetGlobalValidRRId();
	if (prrTmp->id == -1) {
		printf("该系统已无法储存更多记录！如有疑问，请联系管理员！\n");
		_free(prrTmp, RR);
		prrTmp = NULL;
		return NULL;
	}
	prrTmp->patId = pID;
	if (FindPat(prrTmp->patId) == NULL) {
		printf("找不到患者%04d！\n", prrTmp->patId);
		_free(prrTmp, RR);
		prrTmp = NULL;
		return NULL;
	}
	prrTmp->docId = dID;
	if (dID != -1 && FindDocByID(prrTmp->docId) == NULL) {
		printf("找不到医生%04d！\n", prrTmp->docId);
		_free(prrTmp, RR);
		prrTmp = NULL;
		return NULL;
	}
	prrTmp->depId = prrTmp->docId == -1 ? -1 : FindDocByID(prrTmp->docId)->departmentID;
	prrTmp->state = RegisterState;
	prrTmp->regTime = regTime;
	prrTmp->recTime = recTim;

	prrRear->next = prrTmp;
	prrRear = prrTmp;
	prrTmp = NULL;
	return prrRear;
}
CR* AddCR(short pID, short dID,short rrID ,char* result, bool needHos, time_t recTim) {
	_alloc(pcrTmp, CR);

	GET_VALID_ID(CR, pcrFront, pcrTmp->id);
	if (pcrTmp->id == -1) {
		printf("该系统已无法储存更多记录！如有疑问，请联系管理员！\n");
		_free(pcrTmp, CR);
		pcrTmp = NULL;
		return NULL;
	}
	pcrTmp->patId = pID;
	if (FindPat(pcrTmp->patId) == NULL) {
		printf("找不到患者%04d！\n", pcrTmp->patId);
		_free(pcrTmp, CR);
		pcrTmp = NULL;
		return NULL;
	}
	pcrTmp->docId = dID;
	if (dID != -1 && FindDocByID(pcrTmp->docId) == NULL) {
		printf("找不到医生%04d！\n", pcrTmp->docId);
		_free(pcrTmp, CR);
		pcrTmp = NULL;
		return NULL;
	}
	pcrTmp->depId = pcrTmp->docId == -1 ? -1 : FindDocByID(pcrTmp->docId)->departmentID;

	strcpy(pcrTmp->result, result);
	pcrTmp->needHos = needHos;
	pcrTmp->RRId = rrID;
	pcrTmp->recTime = recTim;

	pcrRear->next = pcrTmp;
	pcrRear = pcrTmp;
	pcrTmp = NULL;
	return pcrRear;
}
ER* AddER(short pID, short dID, char* item, char* result, short CRID, time_t recTim) {
	_alloc(perTmp, ER);

	GET_VALID_ID(ER, perFront, perTmp->id);
	if (perTmp->id == -1) {
		printf("该系统已无法储存更多记录！如有疑问，请联系管理员！\n");
		_free(perTmp, ER);
		perTmp = NULL;
		return NULL;
	}
	perTmp->patId = pID;
	if (FindPat(perTmp->patId) == NULL) {
		printf("找不到患者%04d！\n", perTmp->patId);
		_free(perTmp, ER);
		perTmp = NULL;
		return NULL;
	}
	perTmp->docId = dID;
	if (dID != -1 && FindDocByID(perTmp->docId) == NULL) {
		printf("找不到医生%04d！\n", perTmp->docId);
		_free(perTmp, ER);
		perTmp = NULL;
		return NULL;
	}
	perTmp->depId = perTmp->docId == -1 ? -1 : FindDocByID(perTmp->docId)->departmentID;

	strcpy(perTmp->item, item);
	strcpy(perTmp->result, result);
	perTmp->CRId = CRID;
	perTmp->recTime = recTim;

	perRear->next = perTmp;
	perRear = perTmp;
	perTmp = NULL;
	return perRear;
}
AR* AddAR(short pID, short dID, short wardId, int daysOfAdmit, short CRID,time_t recTim) {
	_alloc(parTmp, AR);

	GET_VALID_ID(AR, parFront, parTmp->id);
	if (parTmp->id == -1) {
		printf("该系统已无法储存更多记录！如有疑问，请联系管理员！\n");
		_free(parTmp, AR);
		parTmp = NULL;
		return NULL;
	}
	parTmp->patId = pID;
	if (FindPat(parTmp->patId) == NULL) {
		printf("找不到患者%04d！\n", parTmp->patId);
		_free(parTmp, AR);
		parTmp = NULL;
		return NULL;
	}
	parTmp->docId = dID;
	if (dID != -1 && FindDocByID(parTmp->docId) == NULL) {
		printf("找不到医生%04d！\n", parTmp->docId);
		_free(parTmp, AR);
		parTmp = NULL;
		return NULL;
	}
	if (parTmp->docId != -1)
		parTmp->depId = FindDocByID(parTmp->docId)->departmentID;
	else
		parTmp->depId = -1;

	parTmp->wardId = wardId;
	parTmp->daysOfAdmit = daysOfAdmit;
	parTmp->CRId = CRID;
	parTmp->recTime = recTim;

	parRear->next = parTmp;
	parRear = parTmp;
	parTmp = NULL;
	return parRear;
}
DR* AddDR(short pID, short dID, time_t recTim) {
	_alloc(pdrTmp, DR);

	GET_VALID_ID(DR, pdrFront, pdrTmp->id);
	if (pdrTmp->id == -1) {
		printf("该系统已无法储存更多记录！如有疑问，请联系管理员！\n");
		_free(pdrTmp, DR);
		pdrTmp = NULL;
		return NULL;
	}
	pdrTmp->patId = pID;
	Patient* currPat = FindPat(pdrTmp->patId);
	if (currPat == NULL) {
		printf("找不到患者%04d！\n", pdrTmp->patId);
		_free(pdrTmp, DR);
		pdrTmp = NULL;
		return NULL;
	}
	if (currPat->wardID == -1) {
		printf("该患者未住院！无法添加出院记录\n");
		_free(pdrTmp, DR);
		pdrTmp = NULL;
		return NULL;
	}
	pdrTmp->docId = dID;
	if (dID != -1 && FindDocByID(pdrTmp->docId) == NULL) {
		printf("找不到医生%04d！\n", pdrTmp->docId);
		_free(pdrTmp, DR);
		pdrTmp = NULL;
		return NULL;
	}
	if (pdrTmp->docId != -1)
		pdrTmp->depId = FindDocByID(pdrTmp->docId)->departmentID;
	else
		pdrTmp->depId = -1;
	pdrTmp->wardId = currPat->wardID;

	pdrTmp->recTime = recTim;

	pdrRear->next = pdrTmp;
	pdrRear = pdrTmp;
	pdrTmp = NULL;
	return pdrRear;
}
MR* AddMR(short pID, short dID, short* medList, int* medCntList, int medCnt,short CRID, time_t recTim) {
	_alloc(pmrTmp, MR);

	GET_VALID_ID(MR, pmrFront, pmrTmp->id);
	if (pmrTmp->id == -1) {
		printf("该系统已无法储存更多记录！如有疑问，请联系管理员！\n");
		_free(pmrTmp, MR);
		pmrTmp = NULL;
		return NULL;
	}
	pmrTmp->patId = pID;
	if (FindPat(pmrTmp->patId) == NULL) {
		printf("找不到患者%04d！\n", pmrTmp->patId);
		_free(pmrTmp, MR);
		pmrTmp = NULL;
		return NULL;
	}
	pmrTmp->docId = dID;
	if (dID != -1 && FindDocByID(pmrTmp->docId) == NULL) {
		printf("找不到医生%04d！\n", pmrTmp->docId);
		_free(pmrTmp, MR);
		pmrTmp = NULL;
		return NULL;
	}

	for (int i = 0; i < medCnt; i++) {
		pmrTmp->medList[i] = medList[i];
		pmrTmp->medCntList[i] = medCntList[i];
	}
	pmrTmp->medCnt = medCnt;
	pmrTmp->CRId = CRID;
	pmrTmp->payed = 0;
	pmrTmp->recTime = recTim;

	pmrRear->next = pmrTmp;
	pmrRear = pmrTmp;
	pmrTmp = NULL;
	return pmrRear;
}

int FindRRByDoc(short Did, RR** ret) {
	int siz = 0;
	RR* tmp = prrFront->next;

	while (tmp != NULL) {
		// 匹配医生ID + 未就诊
		if (tmp->docId == Did && tmp->state == 0) {
			ret[siz++] = tmp;
		}
		tmp = tmp->next;
	}

	return siz;
}

int FindRRByPat(short Pid, RR** ret) {
	int siz = 0;
	FIND_RECORD_BY_PAT(RR, prrFront, Pid, ret, siz);
	if (siz >= MAX_REC_CNT) {
		printf("挂号记录超过上限！仅展示前%d条记录\n", MAX_REC_CNT);
		return MAX_REC_CNT;
	}
	return siz;
}
int FindCRByPat(short Pid, CR** ret) {
	int siz = 0;
	FIND_RECORD_BY_PAT(CR, pcrFront, Pid, ret, siz);
	if (siz >= MAX_REC_CNT) {
		printf("看病记录超过上限！仅展示前%d条记录\n", MAX_REC_CNT);
		return MAX_REC_CNT;
	}
	return siz;
}
int FindERByPat(short Pid, ER** ret) {
	int siz = 0;
	FIND_RECORD_BY_PAT(ER, perFront, Pid, ret, siz);
	if (siz >= MAX_REC_CNT) {
		printf("检查记录超过上限！仅展示前%d条记录\n", MAX_REC_CNT);
		return MAX_REC_CNT;
	}
	return siz;
}
int FindARByPat(short Pid, AR** ret) {
	int siz = 0;
	FIND_RECORD_BY_PAT(AR, parFront, Pid, ret, siz);
	if (siz >= MAX_REC_CNT) {
		printf("入院记录超过上限！仅展示前%d条记录\n", MAX_REC_CNT);
		return MAX_REC_CNT;
	}
	return siz;
}
int FindDRByPat(short Pid, DR** ret) {
	int siz = 0;
	FIND_RECORD_BY_PAT(DR, pdrFront, Pid, ret, siz);
	if (siz >= MAX_REC_CNT) {
		printf("出院记录超过上限！仅展示前%d条记录\n", MAX_REC_CNT);
		return MAX_REC_CNT;
	}
	return siz;
}
int FindMRByPat(short Pid, MR** ret) {
	int siz = 0;
	FIND_RECORD_BY_PAT(MR, pmrFront, Pid, ret, siz);
	if (siz >= MAX_REC_CNT) {
		printf("处方记录超过上限！仅展示前%d条记录\n", MAX_REC_CNT);
		return MAX_REC_CNT;
	}
	return siz;
}

CR* FindCRByRR(RR* rr) {
	CR* tmp = pcrFront->next;
	while (tmp != NULL) {
		if (tmp->RRId == rr->id) {
			return tmp;
		}
		tmp = tmp->next;
	}
	return tmp;
}
CR* FindCRByID(short id) {
	CR* tmp = pcrFront->next;
	while (tmp != NULL) {
		if (tmp->id == id) {
			return tmp;
		}
		tmp = tmp->next;
	}
	return tmp;
}
int FindERByCR(CR* cr,ER** ret) {
	if (cr == NULL) {
		return 0;
	}
	int siz = 0;
	ER* tmp = perFront->next;
	while (tmp != NULL) {
		if (tmp->CRId == cr->id) {
			ret[siz++] = tmp;
		}
		tmp = tmp->next;
	}
	return siz;
}
AR* FindARByCR(CR* cr) {
	if (cr == NULL) {
		return NULL;
	}
	AR* tmp = parFront->next;
	while (tmp != NULL) {
		if (tmp->CRId == cr->id) {
			return tmp;
		}
		tmp = tmp->next;
	}
	return tmp;
}
MR* FindMRByCR(CR* cr) {
	if (cr == NULL) {
		return NULL;
	}
	MR* tmp = pmrFront->next;
	while (tmp != NULL) {
		if (tmp->CRId == cr->id) {
			return tmp;
		}
		tmp = tmp->next;
	}
	return tmp;
}

void PrintRR(RR* r, bool divStyle) {
	if (r == NULL)return;
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   记录类型：挂号记录\n");
	printf("|   记录ID：%04d\n", r->id);
	Patient* pt = FindPat(r->patId);
	if (pt == NULL) {
		printf("记录数据被损坏，请联系管理员处理！\n");
		return;
	}
	printf("|   患者姓名：%s\n", pt->name);
	Doctor* dt = FindDocByID(r->docId);
	if (dt == NULL && r->docId != -1) {
		printf("记录数据被损坏，请联系管理员处理！\n");
		return;
	}
	if (r->state != 2) {
		printf("|   医生姓名：%s\n", r->docId == -1 ? "管理员录入" : dt->name);
	}
	Department* dpt = FindDepByID(r->depId);
	if (dpt == NULL && r->depId != -1) {
		printf("记录数据被损坏，请联系管理员处理！\n");
		return;
	}
	if (r->state != 2) {
		printf("|   部门名称：%s\n", r->depId == -1 ? "无所属部门/部门已删除" : dpt->name);
	}
	// 挂号状态：-1 - 就诊中 0-未就诊 1-已就诊 2-已取消（可根据实际定义调整）
	printf("|   挂号状态：%s\n", r->state == 0 ? "未就诊" : (r->state == 1 ? "已就诊" : r->state == 2 ? "已取消" : "就诊中"));
	tm Reg;
	LocalTime(&Reg, &r->regTime);
	printf("|   预约就诊时间：%d月%d日 %02d:%02d\n", Reg.tm_mon + 1, Reg.tm_mday, Reg.tm_hour, Reg.tm_min);
	PrintRecTime(r->recTime);
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
}
void PrintCR(CR* r, bool divStyle) {
	if (r == NULL)return;
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   记录类型：问诊记录\n");
	printf("|   记录ID：%04d\n", r->id);
	if (r->patId == -1) {
		printf("|   患者姓名：患者信息已删除\n");
	}
	else {
		Patient* pt = FindPat(r->patId);
		if (pt == NULL) {
			printf("记录数据被损坏，请联系管理员处理！\n");
			return;
		}
		else {
			printf("|   患者姓名：%s\n", pt->name);
		}
	}
	Doctor* dt = FindDocByID(r->docId);
	if (dt == NULL && r->docId != -1) {
		printf("记录数据被损坏，请联系管理员处理！\n");
		return;
	}
	printf("|   医生姓名：%s\n", r->docId == -1 ? "管理员录入" : dt->name);
	Department* dpt = FindDepByID(r->depId);
	printf("|   部门名称：%s\n", r->depId == -1 ? "无所属部门/部门已删除" : dpt->name);
	printf("|   诊断结果：%s\n", r->result);
	printf("|   是否建议住院：%s\n", r->needHos ? "是" : "否");
	PrintRecTime(r->recTime);
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
}
void PrintER(ER* r, bool divStyle) {
	if (r == NULL)return;
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   记录类型：检查记录\n");
	printf("|   记录ID：%04d\n", r->id);
	if (r->patId == -1) {
		printf("|   患者姓名：患者信息已删除\n");
	}
	else {
		Patient* pt = FindPat(r->patId);
		if (pt == NULL) {
			printf("记录数据被损坏，请联系管理员处理！\n");
			return;
		}
		else {
			printf("|   患者姓名：%s\n", pt->name);
		}
	}
	Doctor* dt = FindDocByID(r->docId);
	if (dt == NULL && r->docId != -1) {
		printf("记录数据被损坏，请联系管理员处理！\n");
		return;
	}
	printf("|   医生姓名：%s\n", r->docId == -1 ? "管理员录入" : dt->name);
	Department* dpt = FindDepByID(r->depId);
	printf("|   部门名称：%s\n", r->depId == -1 ? "无所属部门/部门已删除" : dpt->name);
	printf("|   检查项目：%s\n", r->item);
	printf("|   检查结果：%s\n", r->result);
	PrintRecTime(r->recTime);
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
}
void PrintAR(AR* r, bool divStyle) {
	if (r == NULL)return;
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   记录类型：入院记录\n");
	printf("|   记录ID：%04d\n", r->id);
	if (r->patId == -1) {
		printf("|   患者姓名：患者信息已删除\n");
	}
	else {
		Patient* pt = FindPat(r->patId);
		if (pt == NULL) {
			printf("记录数据被损坏，请联系管理员处理！\n");
			return;
		}
		else {
			printf("|   患者姓名：%s\n", pt->name);
		}
	}
	Doctor* dt = FindDocByID(r->docId);
	if (dt == NULL && r->docId != -1) {
		printf("记录数据被损坏，请联系管理员处理！\n");
		return;
	}
	printf("|   医生姓名：%s\n", r->docId == -1 ? "管理员录入" : dt->name);
	Department* dpt = FindDepByID(r->depId);
	printf("|   部门名称：%s\n", r->depId == -1 ? "无所属部门/部门已删除" : dpt->name);
	if (r->wardId == -1) {
		printf("|   病房已删除\n");
	}
	else {
		printf("|   病房ID：%04d\n", r->wardId);
	}
	printf("|   拟住院天数：%d\n", r->daysOfAdmit);
	PrintRecTime(r->recTime);
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
}
void PrintDR(DR* r, bool divStyle) {
	if (r == NULL)return;
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   记录类型：出院记录\n");
	printf("|   记录ID：%04d\n", r->id);
	if (r->patId == -1) {
		printf("|   患者姓名：患者信息已删除\n");
	}
	else {
		Patient* pt = FindPat(r->patId);
		if (pt == NULL) {
			printf("记录数据被损坏，请联系管理员处理！\n");
			return;
		}
		else {
			printf("|   患者姓名：%s\n", pt->name);
		}
	}
	Doctor* dt = FindDocByID(r->docId);
	if (dt == NULL && r->docId != -1) {
		printf("记录数据被损坏，请联系管理员处理！\n");
		return;
	}
	printf("|   医生姓名：%s\n", r->docId == -1 ? "管理员录入" : dt->name);
	Department* dpt = FindDepByID(r->depId);
	printf("|   部门名称：%s\n", r->depId == -1 ? "无所属部门/部门已删除" : dpt->name);
	if (r->wardId == -1) {
		printf("|   病房已删除\n");
	}
	else {
		printf("|   病房ID：%04d\n", r->wardId);
	}
	
	PrintRecTime(r->recTime);
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
}
void PrintMR(MR* r, bool divStyle) {
	if (r == NULL)return;
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
	printf("|   记录类型：用药记录\n");
	printf("|   记录ID：%04d\n", r->id);
	if (r->patId == -1) {
		printf("|   患者姓名：患者信息已删除\n");
	}
	else {
		Patient* pt = FindPat(r->patId);
		if (pt == NULL) {
			printf("记录数据被损坏，请联系管理员处理！\n");
			return;
		}
		else {
			printf("|   患者姓名：%s\n", pt->name);
		}
	}
	Doctor* dt = FindDocByID(r->docId);
	if (dt == NULL && r->docId != -1) {
		printf("记录数据被损坏，请联系管理员处理！\n");
		return;
	}
	printf("|   开单医生：%s\n", r->docId == -1 ? "管理员录入" : dt->name);
	// 遍历打印药品清单
	printf("|   用药清单：\n");
	for (int i = 0; i < r->medCnt; i++) {
		// 跳过已删除药品（ID 为 -1）或数量为 0 的项
		if (r->medList[i] == -1 || r->medCntList[i] == 0) {
			printf("|      第%d项：药品已删除\n", i + 1);
			continue;
		}

		Drug* med = FindDrug(r->medList[i]);
		if (med == NULL) {
			printf("|      第%d项：药品数据异常\n", i + 1);
		}
		else {
			printf("|      第%d项：%-10s x %d 份\n", i + 1, med->name, r->medCntList[i]);
		}
	}
	PrintRecTime(r->recTime);
	if (divStyle)PRINT_DIV_THICK();
	else PRINT_DIV();
}

void PrintAllRR(int pID) {
	RR* allRec[MAX_REC_CNT];
	int siz = FindRRByPat(pID, allRec);
	PRINT_DIV_THICK();
	for (int i = 0; i < siz; i++) {
		PrintRR(allRec[i], false);
	}
	PRINT_DIV_THICK();
}
void PrintAllCR(int pID) {
	CR* allRec[MAX_REC_CNT];
	int siz = FindCRByPat(pID, allRec);
	PRINT_DIV_THICK();
	for (int i = 0; i < siz; i++) {
		PrintCR(allRec[i], false);
	}
	PRINT_DIV_THICK();
}
void PrintAllER(int pID) {
	ER* allRec[MAX_REC_CNT];
	int siz = FindERByPat(pID, allRec);
	PRINT_DIV_THICK();
	for (int i = 0; i < siz; i++) {
		PrintER(allRec[i], false);
	}
	PRINT_DIV_THICK();
}
void PrintERByCR(CR* cr) {
	ER* allrec[MAX_REC_CNT];
	int siz = FindERByCR(cr, allrec);
	PRINT_DIV_THICK();
	if (siz == 0) {
		printf("暂无检查记录！\n");
	}
	for (int i = 0; i < siz; i++) {
		PrintER(allrec[i], false);
	}
	PRINT_DIV_THICK();
}

void PrintAllAR(int pID) {
	AR* allRec[MAX_REC_CNT];
	int siz = FindARByPat(pID, allRec);
	PRINT_DIV_THICK();
	for (int i = 0; i < siz; i++) {
		PrintAR(allRec[i], false);
	}
	PRINT_DIV_THICK();
}

void PrintAllDR(int pID) {
	DR* allRec[MAX_REC_CNT];
	int siz = FindDRByPat(pID, allRec);
	PRINT_DIV_THICK();
	for (int i = 0; i < siz; i++) {
		PrintDR(allRec[i], false);
	}
	PRINT_DIV_THICK();
}

void PrintAllMR(int pID) {
	MR* allRec[MAX_REC_CNT];
	int siz = FindMRByPat(pID, allRec);
	PRINT_DIV_THICK();
	for (int i = 0; i < siz; i++) {
		PrintMR(allRec[i], false);
	}
	PRINT_DIV_THICK();
}

//bool ModifyRR(short Rid);
//
//bool ModifyCR(short Rid);
//
//bool ModifyER(short Rid);
//
//bool ModifyAR(short Rid);
//
//bool ModifyDR(short Rid);
//
//bool ModifyMR(short Rid);

#include "ward.h"  // 确保在文件开头或此处包含

// ========== 辅助函数：从带头节点的链表中删除指定 ID 的节点 ==========
// 返回被删除节点的指针，失败返回 NULL
static RR* DeleteRRNode(short id) {
	RR* prev = prrFront;  // 头节点
	while (prev->next != NULL && prev->next->id != id)
		prev = prev->next;
	if (prev->next == NULL) return NULL;
	RR* target = prev->next;
	prev->next = target->next;
	if (prrRear == target) prrRear = prev;
	return target;
}

static CR* DeleteCRNode(short id) {
	CR* prev = pcrFront;
	while (prev->next != NULL && prev->next->id != id)
		prev = prev->next;
	if (prev->next == NULL) return NULL;
	CR* target = prev->next;
	prev->next = target->next;
	if (pcrRear == target) pcrRear = prev;
	return target;
}

static ER* DeleteERNode(short id) {
	ER* prev = perFront;
	while (prev->next != NULL && prev->next->id != id)
		prev = prev->next;
	if (prev->next == NULL) return NULL;
	ER* target = prev->next;
	prev->next = target->next;
	if (perRear == target) perRear = prev;
	return target;
}

static AR* DeleteARNode(short id) {
	AR* prev = parFront;
	while (prev->next != NULL && prev->next->id != id)
		prev = prev->next;
	if (prev->next == NULL) return NULL;
	AR* target = prev->next;
	prev->next = target->next;
	if (parRear == target) parRear = prev;
	return target;
}

static DR* DeleteDRNode(short id) {
	DR* prev = pdrFront;
	while (prev->next != NULL && prev->next->id != id)
		prev = prev->next;
	if (prev->next == NULL) return NULL;
	DR* target = prev->next;
	prev->next = target->next;
	if (pdrRear == target) pdrRear = prev;
	return target;
}

static MR* DeleteMRNode(short id) {
	MR* prev = pmrFront;
	while (prev->next != NULL && prev->next->id != id)
		prev = prev->next;
	if (prev->next == NULL) return NULL;
	MR* target = prev->next;
	prev->next = target->next;
	if (pmrRear == target) pmrRear = prev;
	return target;
}

// ========== 公开的删除函数 ==========

bool DeleteER(short id) {
	ER* target = DeleteERNode(id);
	if (target == NULL) {
		printf("未找到 ID 为 %04d 的检查记录。\n", id);
		return false;
	}
	_free(target, ER);
	printf("检查记录 %04d 已删除。\n", id);
	return true;
}

bool DeleteDR(short id) {
	DR* target = DeleteDRNode(id);
	if (target == NULL) {
		printf("未找到 ID 为 %04d 的出院记录。\n", id);
		return false;
	}
	_free(target, DR);
	printf("出院记录 %04d 已删除。\n", id);
	return true;
}

bool DeleteMR(short id) {
	MR* target = DeleteMRNode(id);
	if (target == NULL) {
		printf("未找到 ID 为 %04d 的处方记录。\n", id);
		return false;
	}
	_free(target, MR);
	printf("处方记录 %04d 已删除。\n", id);
	return true;
}

bool DeleteAR(short id) {
	AR* target = DeleteARNode(id);
	if (target == NULL) {
		printf("未找到 ID 为 %04d 的入院记录。\n", id);
		return false;
	}

	// 释放床位
	Patient* pat = FindPat(target->patId);
	if (pat != NULL && pat->wardID == target->wardId) {
		Ward* ward = FindWard(target->wardId);
		if (ward != NULL) {
			for (int i = 0; i < MAX_BED_CNT; i++) {
				if (ward->beds[i] == pat->id) {
					ward->beds[i] = -1;
					ward->currentPatientCount--;
					break;
				}
			}
		}
		pat->wardID = -1;
	}

	_free(target, AR);
	printf("入院记录 %04d 已删除，已释放对应床位。\n", id);
	return true;
}

bool DeleteCR(short id) {
	CR* target = DeleteCRNode(id);
	if (target == NULL) {
		printf("未找到 ID 为 %04d 的问诊记录。\n", id);
		return false;
	}

	// 级联删除关联的检查记录
	ER* erList[MAX_REC_CNT];
	int erCount = FindERByCR(target, erList);
	for (int i = 0; i < erCount; i++) {
		DeleteER(erList[i]->id);
	}

	// 级联删除关联的入院记录
	AR* ar = FindARByCR(target);
	if (ar != NULL) {
		DeleteAR(ar->id);
	}

	// 级联删除关联的处方记录
	MR* mr = FindMRByCR(target);
	if (mr != NULL) {
		DeleteMR(mr->id);
	}

	// 注意：CR 被删除后，如果有 RR 指向它，RR 的关联会悬空，但 RR 本身仍保留。
	// 根据设计，RR 归档后通常不应删除，此处不处理。

	_free(target, CR);
	printf("问诊记录 %04d 及其关联的检查、入院、处方记录已全部删除。\n", id);
	return true;
}

bool DeleteRR(short id) {
	RR* target = DeleteRRNode(id);
	if (target == NULL) {
		printf("未找到 ID 为 %04d 的挂号记录。\n", id);
		return false;
	}

	// 查找并删除关联的问诊记录
	CR* cr = FindCRByRR(target);
	if (cr != NULL) {
		printf("发现关联的问诊记录 %04d，将一并删除。\n", cr->id);
		DeleteCR(cr->id);
	}

	_free(target, RR);
	printf("挂号记录 %04d 已删除。\n", id);
	return true;
}