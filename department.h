#pragma once
#include "structs.h"
#include "scan.h"
#include "doctor.h"
#include "drug.h"
#include "ward.h"

#define MAX_DEP_CNT 6
extern Department* pDepFront;
extern Department* pDepRear;
extern Department* pDepTmp;

void LoadDepFromFile();

bool SaveDepToFile();

bool AddDep();

void PrintDepInfo(Department* Dep, bool printDetail);

void PrintAllDepInfo();

Department* FindDepByID(short id);

Department* FindDepByName(char* name);

int FindAllDep(Department** ret);

bool ModifyDep(short id);

bool DeleteDep(short id);

/// <summary>
/// 录入部门信息
/// </summary>
/// <param name="str">提示信息</param>
/// <param name="canFF">可以无所属部门</param>
/// <returns></returns>
short ScanDepartment(const char* str, bool canFF);