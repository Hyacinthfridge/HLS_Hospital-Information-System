// config.c
#include "config.h"
#include <stdio.h>
#include <string.h>

#define CONFIG_FILE "config.dat"

int LOWEST_MEDICINE_CNT = 10;
char ADMIN_PASS[SHORT_STR_LENGTH] = "1";
char DRUG_PASS[SHORT_STR_LENGTH] = "1";
Money currHospitalMoney = 200000000;
Money registerMoney = 200;
Money GWMoney = 10000;
Money ICUMoney = 500000;
Money IWMoney = 5000;

bool LoadConfig(void) {
    FILE* f = fopen(CONFIG_FILE, "rb");
    if (f == NULL) {
        printf("配置文件不存在，使用默认配置。\n");
        return false;
    }

    // 按顺序读取
    if (fread(&LOWEST_MEDICINE_CNT, sizeof(int), 1, f) != 1) goto error;
    if (fread(ADMIN_PASS, sizeof(char), SHORT_STR_LENGTH, f) != SHORT_STR_LENGTH) goto error;
    if (fread(DRUG_PASS, sizeof(char), SHORT_STR_LENGTH, f) != SHORT_STR_LENGTH) goto error;
    if (fread(&currHospitalMoney, sizeof(Money), 1, f) != 1) goto error;
    if (fread(&registerMoney, sizeof(Money), 1, f) != 1) goto error;
    if (fread(&GWMoney, sizeof(Money), 1, f) != 1) goto error;
    if (fread(&ICUMoney, sizeof(Money), 1, f) != 1) goto error;
    if (fread(&IWMoney, sizeof(Money), 1, f) != 1) goto error;

    fclose(f);
    return true;

error:
    printf("配置文件损坏，使用默认配置。\n");
    fclose(f);
    return false;
}

bool SaveConfig(void) {
    FILE* f = fopen(CONFIG_FILE, "wb");
    if (f == NULL) {
        printf("无法写入配置文件，请检查磁盘权限！\n");
        return false;
    }

    bool ok = true;
    if (fwrite(&LOWEST_MEDICINE_CNT, sizeof(int), 1, f) != 1) ok = false;
    if (fwrite(ADMIN_PASS, sizeof(char), SHORT_STR_LENGTH, f) != SHORT_STR_LENGTH) ok = false;
    if (fwrite(DRUG_PASS, sizeof(char), SHORT_STR_LENGTH, f) != SHORT_STR_LENGTH) ok = false;
    if (fwrite(&currHospitalMoney, sizeof(Money), 1, f) != 1) ok = false;
    if (fwrite(&registerMoney, sizeof(Money), 1, f) != 1) ok = false;
    if (fwrite(&GWMoney, sizeof(Money), 1, f) != 1) ok = false;
    if (fwrite(&ICUMoney, sizeof(Money), 1, f) != 1) ok = false;
    if (fwrite(&IWMoney, sizeof(Money), 1, f) != 1) ok = false;

    fclose(f);
    return ok;
}