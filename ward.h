#pragma once
#include "structs.h"
#include "scan.h"
#include "department.h"
#include "patient.h"

extern Ward* pWardFront;
extern Ward* pWardRear;
extern Ward* pWardTmp;

void LoadWardFromFile();

bool SaveWardToFile();

void AddWard();

void PrintWardInfo(Ward* ward, bool PrintDetail, bool divStyleThick);

void PrintAllWardInfo();

Ward* FindWard(short Wid);

/// <summary>
/// 按照科室查找所有病房
/// </summary>
/// <param name="dep">科室</param>
/// <param name="ret">返回一个数组</param>
/// <returns>数组大小</returns>
int FindAllWardByDepartment(Department* dep, Ward** ret);

bool ModifyWard(short Wid);

bool DeleteWard(short Wid);

