#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
typedef long long Money;

Money createMoney(int yuan, int jiao, int fen);

void PrintMoney(Money m);
#define PRINT_DIV_THICK() printf("==============================================\n")
#define PRINT_DIV() printf("|--------------------------------------------\n")

#define NAME_LENGTH 50
#define SHORT_STR_LENGTH 50
#define LONG_STR_LENGTH 100

#define MAX_MONEY 20000000000

#define MAX_MEDICINE_CNT 100
#define MAX_PAT_CNT 200
#define MAX_DOC_CNT 50
#define MAX_BED_CNT 3

#define SLOTS_PER_HOUR 5

void pay();