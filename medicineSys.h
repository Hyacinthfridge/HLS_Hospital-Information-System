#pragma once
#include "drug.h"
#include "record.h"

MR* createPrescription(Doctor* doc, Patient* pat, CR* cr);

void patViewPrescription(Patient* pat);

void menu_drug();