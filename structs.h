#pragma once
#include "common.h"

typedef struct Department {
    short id;
    char name[NAME_LENGTH];
    char teleNumber[SHORT_STR_LENGTH];
    char description[LONG_STR_LENGTH];

    struct Department* next;
}Department;

typedef struct Patient{
    short id;
    char name[NAME_LENGTH];
    int gender;//1/2
    char teleNumber[SHORT_STR_LENGTH];
    char homeAddress[LONG_STR_LENGTH];
	char PMH[LONG_STR_LENGTH];//既往病史
    short wardID;//未住院则为-1
	Money reminAR;
	char password[SHORT_STR_LENGTH];

    struct Patient* next;
} Patient;

/// <summary>
/// ID
/// 医生名称
/// 医生职称
/// 医生科室ID
/// 医生工作时间 0->开始时间 1->结束时间
/// </summary>
typedef struct Doctor {
    short id;
    char name[NAME_LENGTH];
    char duty[SHORT_STR_LENGTH];//主任医师,副主任医师,主治医师,住院医师,普通医师
    short departmentID;
	time_t workTime[2];
	char password[SHORT_STR_LENGTH];

    struct Doctor* next;
} Doctor;

typedef struct Drug {
    short id;
    char name[NAME_LENGTH];
    char tradeName[NAME_LENGTH];
    char altName[NAME_LENGTH];
    int stock;
    Money price;
    short departmentID;
    char description[LONG_STR_LENGTH];

    struct Drug* next;
} Drug;

enum WARD_TYPE {
    GW,         //普通病房
    ICU,
    IW          //隔离病房
};

typedef struct Ward {
	short id;               // 病房ID（不变）
	int type;                // 病房类型（不变）
	short departmentID;      // 所属科室ID（不变）
	short beds[MAX_BED_CNT];           // 床位数组（固定3张床，保留不变）

	int totalBedCount;       // 总床位数（固定 = 3，用于统一逻辑判断）
	int currentPatientCount; // 当前住院人数（入院++、出院--，判断满床/删病房用）

	struct Ward* next;
} Ward;

typedef struct RegisterRecord {
	short id;
	short patId;
	short docId;
	short depId;
	time_t regTime;
	int state;	//-1：就诊中 0：未就诊 1：已就诊（归档） 2：已取消（归档）
	time_t recTime;

	struct RegisterRecord* next;
}RR;
typedef struct ConsultRecord {
	short id;
	short patId;
	short docId;
	short depId;
	char result[LONG_STR_LENGTH];
	bool needHos;
	short RRId;
	time_t recTime;

	struct ConsultRecord* next;
}CR;
typedef struct ExamineRecord {
	short id;
	short patId;
	short docId;
	short depId;
	char item[LONG_STR_LENGTH];
	char result[LONG_STR_LENGTH];
	short CRId;
	time_t recTime;

	struct ExamineRecord* next;
}ER;
typedef struct AdmitRecord {
	short id;
	short patId;
	short docId;
	short depId;
	short wardId;
	int daysOfAdmit;
	short CRId;
	time_t recTime;

	struct AdmitRecord* next;
}AR;
typedef struct DischargeRecord {
	short id;
	short patId;
	short docId;
	short depId;
	short wardId;
	time_t recTime;

	struct DischargeRecord* next;
}DR;
typedef struct MedicineRecord {
	short id;
	short patId;
	short docId;
	short medList[MAX_MEDICINE_CNT];
	int medCntList[MAX_MEDICINE_CNT];
	int medCnt;
	short CRId;
	int payed;//0-未付款 1-已付款 2-已取药
	time_t recTime;

	struct MedicineRecord* next;
}MR;