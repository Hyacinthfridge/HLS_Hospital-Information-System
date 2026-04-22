#pragma once
#include "structs.h"
#include "scan.h"
#include "department.h"
#include "registerSys.h"

extern Doctor* pDocFront;
extern Doctor* pDocRear;
extern Doctor* pDocTmp;

void LoadDocFromFile();

bool SaveDocToFile();

void AddDoc();

void PrintDocInfo(Doctor* doc, bool printDiv);

void PrintAllDocInfo();

Doctor* FindDocByID(short Did);

/// <summary>
/// 按照科室查找所有医生
/// </summary>
/// <param name="dep">科室</param>
/// <param name="ret">返回一个医生数组</param>
/// <returns>数组大小</returns>
int FindAllDocByDepartment(Department* dep, Doctor** ret);

bool ModifyDoc(short Did);

bool DeleteDoc(short Did);