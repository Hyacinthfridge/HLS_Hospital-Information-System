#pragma once
#include "record.h"
#include "patient.h"
#include "doctor.h"
#include "medicineSys.h"
#include "InpatientSys.h"

// 全局挂号链表（活跃队列：未就诊/待处理）
extern RR* active_prrFront;
extern RR* active_prrTmp;
extern RR* active_prrRear;

// 文件操作
void LoadRegFromFile();
bool SaveRegToFile();

// 新增挂号记录
RR* AddReg(short pID, short dID, short depID, time_t regTime, time_t recTim, bool manual);

// 根据患者ID查找当前活跃的挂号记录（未就诊或就诊中）
RR* FindActiveRRByPat(short patID);

// 删除挂号记录
bool DeleteReg(RR* node);

// 患者挂号入口
bool Register_pat(short patID);

// 医生处理挂号入口
void Register_doc(short docID);