#pragma once
#include "common.h"
#include "structs.h"

// 交易类型
enum TransType {
    TRANS_INCOME,      // 收入
    TRANS_EXPENSE      // 支出
};

// 交易子类型（用于描述）
enum TransSubType {
    SUB_REGISTER,      // 挂号费
    SUB_PRESCRIPTION,  // 处方费
    SUB_ADMIT,         // 住院预缴
    SUB_DRUG_IN,       // 药品入库支出
    SUB_OTHER
};

typedef struct Transaction {
    int id;                     // 流水号（自增）
    time_t time;                // 发生时间
    TransType type;             // 收入/支出
    TransSubType subType;       // 具体类型
    Money amount;               // 金额
    char description[LONG_STR_LENGTH]; // 描述（如关联记录ID）
    struct Transaction* next;
} Transaction;

extern Transaction* pTransFront;
extern Transaction* pTransRear;

void LoadTransactionFromFile(void);
bool SaveTransactionToFile(void);
Transaction* AddTransaction(TransType type, TransSubType subType, Money amount, const char* desc);

// 报表统计相关函数
void PrintFinancialReport(time_t start, time_t end);      // 打印时间段内流水汇总
void PrintWardUsageReport(void);                          // 打印病房使用状况
void PrintDoctorBusyReport(void);                         // 打印医生繁忙程度（按挂号数排序）
void PrintMedicineSalesReport(void);                       // 药品销量统计