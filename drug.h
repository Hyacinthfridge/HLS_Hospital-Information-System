#pragma once
#include "structs.h"
#include "scan.h"
#include "department.h"

extern Drug* pDrugFront;
extern Drug* pDrugRear;
extern Drug* pDrugTmp;

void LoadDrugFromFile();

bool SaveDrugToFile();

void AddDrug();

void PrintDrugInfo(Drug* drug, bool divStyleThick);

void PrintAllDrugInfo();

Drug* FindDrug(short Did);

/// <summary>
/// 按照科室查找所有药品
/// </summary>
/// <param name="dep">科室</param>
/// <param name="ret">返回一个数组</param>
/// <param name="canFF">是否找到无所属部门</param>
/// <returns>数组大小</returns>
int FindAllDrugByDepartment(Department* dep, Drug** ret, bool canFF);

int FindAllDrug(Drug** ret);

bool ModifyDrug(short Did);

bool DeleteDrug(short Did);

bool checkDrugValid(Drug* drug, int count);

bool stockIn(Drug* drug, int count);
bool stockOut(Drug* drug, int count);

bool drugLowWarning();

