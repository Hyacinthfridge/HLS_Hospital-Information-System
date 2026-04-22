#pragma once
#include "structs.h"
#include "scan.h"
#include "department.h"
#include "ward.h"

extern Patient* pPatFront;
extern Patient* pPatRear;
extern Patient* pPatTmp;

bool LoadPatFromFile();

bool SavePatToFile();

Patient* AddPat(short pId, char* name, int gender, char* tele, char* home, char* pmh, char* pass);

void PrintPatInfo(Patient* pat, bool divStyleThick);

void PrintAllPatInfo();

Patient* FindPat(short Pid);

/// <summary>
/// 通过名字查询所有患者
/// </summary>
/// <param name="name">患者姓名</param>
/// <param name="ret">返回所有同名患者数组</param>
/// <returns>返回数组大小</returns>
int FindAllPatByName(char* name, Patient** ret);

int FindPatByNameFuzzy(const char* keyword, Patient** ret);

bool ModifyPat(short Pid);

bool ModifyPat_pat(short Pid);

bool DeletePat(short Pid);

