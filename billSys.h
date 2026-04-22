#pragma once
#include "drug.h"
#include "config.h"
#include "transaction.h"

bool payMR(Patient* pat);

bool payRR(RR* rr);

bool payAR(Patient* pat);

bool payAR_auto(Patient* pat, Money m);

void menu_pay(Patient* pat);