#pragma once
#include "ward.h"
#include "record.h"
#include "billSys.h"

AR* AdmitPat(short Wid, short dId, short pId, int daysOfAdmit, short CRID, time_t recTim);

DR* DischargePat(short dId, short pId, time_t recTim, time_t inpatientTim, bool autoDis);

void autoDischargeAllPat();

void autoDischargePat(short pid);