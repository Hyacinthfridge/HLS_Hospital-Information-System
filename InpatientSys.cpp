#include "InpatientSys.h"

AR* AdmitPat(short Wid, short dId, short pId, int daysOfAdmit, short CRID, time_t recTim) {
	AR* record = NULL;
	Patient* pat = NULL;
	bool admit = false;
	pWardTmp = FindWard(Wid);
	if (pWardTmp == NULL) {
		printf("没找到该ID对应的病房\n");
		return NULL;
	}
	if (pWardTmp->currentPatientCount == MAX_BED_CNT) {
		pWardTmp = NULL;
		return NULL;
	}
	pat = FindPat(pId);
	if (pat == NULL) {
		printf("没找到该病人\n");
		pWardTmp = NULL;
		return NULL;
	}
	for (int i = 0; i < MAX_BED_CNT; i++) {
		if (pWardTmp->beds[i] == -1) {
			admit = true;
			pWardTmp->beds[i] = pat->id;
			pat->wardID = Wid;
			pWardTmp->currentPatientCount++;
			break;
		}
	}
	if (!admit) {
		//该病房无空位
		return NULL;
	}
	record = AddAR(pat->id, dId, pWardTmp->id, daysOfAdmit, CRID, recTim);
	if (record == NULL) {
		printf("办理入院失败！\n失败原因：生成住院记录失败\n");
		return NULL;
	}
	Money preMoney;
	switch (pWardTmp->type) {
	case GW:
		preMoney = GWMoney * min(3, daysOfAdmit);
		break;
	case ICU:
		preMoney = ICUMoney * min(3, daysOfAdmit);
		break;
	case IW:
		preMoney = IWMoney * min(3, daysOfAdmit);
		break;
	}
	payAR_auto(pat, preMoney);
	printf("病人%s已成功办理入院！\n", pat->name);
	printf("入院病房信息：\n");
	PrintWardInfo(pWardTmp, false, true);
	pWardTmp = NULL;
	return record;
}

DR* DischargePat(short dId,short pId, time_t recTim,time_t inpatientTim,bool autoDis) {
	Patient* patTmp = FindPat(pId);
	if (patTmp == NULL) {
		printf("没找到该ID对应的病人\n");
		sleep(500);
		return NULL;
	}
	if (patTmp->wardID == -1) {
		printf("该病人未住院！\n");
		sleep(500);
		return NULL;
	}

	pWardTmp = FindWard(patTmp->wardID);
	if (pWardTmp == NULL) {
		//理论上跑不到，删病房的时候加判断了
		printf("病人绑定的病房不存在！数据异常，请联系管理员处理\n");
		patTmp->wardID = -1;//那就强行处理一下
		sleep(500);
		return NULL;
	}
	bool bedFound = false;
	for (int i = 0; i < 3; i++) {
		if (pWardTmp->beds[i] == pId) {
			pWardTmp->beds[i] = -1;//释放
			bedFound = true;
			break;
		}
	}
	//这个应该不会跑到吧。。。
	if (!bedFound) {
		printf("病人占用的床位不存在！数据异常，请联系管理员处理\n");
	}
	DR* record = NULL;
	record = AddDR(patTmp->id, dId, recTim);
	if (record == NULL) {
		printf("办理出院失败！原因：出院记录生成失败\n");
		sleep(500);
		return NULL;
	}
	//计算住院费
	time_t now = getCurrTime();
	int actualDays = (int)(difftime(now, inpatientTim) / 86400) + 1;
	Money dailyCost = 0;
	switch (pWardTmp->type) {
	case GW: dailyCost = GWMoney; break;
	case ICU: dailyCost = ICUMoney; break;
	case IW: dailyCost = IWMoney; break;
	}
	Money totalCost = dailyCost * actualDays;
	// 从预付款中扣，不够就归零（演示用，不处理欠费）
	patTmp->reminAR = patTmp->reminAR - totalCost;
	if (patTmp->reminAR <= 0)printf("病人%s（ID：%04d）住院余额欠费，请尽快提醒缴费！\n", patTmp->name, patTmp->id);
	if(!autoDis){
		if (ScanBoolean("是否查看出院记录？(y/n)")) {
			PrintDR(record, true);
		}
	}
	patTmp->wardID = -1;
	pWardTmp->currentPatientCount--;
	if(!autoDis)_pause();
	pWardTmp = NULL;
	return record;
}

void autoDischargeAllPat() {
	AR* tmp = parFront->next;
	while (tmp != NULL) {
		if ((tmp->recTime + tmp->daysOfAdmit * 86400) <= getCurrTime()) {
			DischargePat(tmp->docId, tmp->patId, getCurrTime(), tmp->recTime, true);
		}
		tmp = tmp->next;
	}
}

void autoDischargePat(short pid) {
	AR* tmp = parFront->next;
	Patient* currPat = FindPat(pid);
	if (currPat == NULL)return;
	if (currPat->wardID == -1)return;
	while (tmp != NULL) {
		if (tmp->patId == pid) {
			if ((tmp->recTime + tmp->daysOfAdmit * 86400) <= getCurrTime()) {
				DischargePat(tmp->docId, tmp->patId, getCurrTime(), tmp->recTime, true);
				printf("检测到当前时间晚于预计出院时间，您已自动出院！\n");
			}
		}
		tmp = tmp->next;
	}
}