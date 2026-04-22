// config.h
#pragma once
#include "common.h"

extern int LOWEST_MEDICINE_CNT;
extern char ADMIN_PASS[SHORT_STR_LENGTH];
extern char DRUG_PASS[SHORT_STR_LENGTH];
extern Money currHospitalMoney;
extern Money registerMoney;
extern Money GWMoney;
extern Money ICUMoney;
extern Money IWMoney;

bool LoadConfig(void);
bool SaveConfig(void);