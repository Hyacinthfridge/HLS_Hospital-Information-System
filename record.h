#pragma once
#include "structs.h"
#include "scan.h"
#include "doctor.h"
#include "patient.h"

#define MAX_REC_CNT 100
// RR CR ER AR DR MR 结构体指针声明
//以下函数只能被动调用！！！
extern RR* prrFront;
extern RR* prrRear;
extern RR* prrTmp;

extern CR* pcrFront;
extern CR* pcrRear;
extern CR* pcrTmp;

extern ER* perFront;
extern ER* perRear;
extern ER* perTmp;

extern AR* parFront;
extern AR* parRear;
extern AR* parTmp;

extern DR* pdrFront;
extern DR* pdrRear;
extern DR* pdrTmp;

extern MR* pmrFront;
extern MR* pmrRear;
extern MR* pmrTmp;

void LoadRecordFromFile();

bool SaveRecordToFile();

// 兼容MSVC的通用查找宏
// 参数：结构体类型, 链表头, 查找ID, 结果指针（用来接收找到的节点）
#define FIND_RECORD(rType, head, rid, result) do { \
    rType* tmp = (head->next); \
    while (tmp != NULL && tmp->id != (rid)) { \
        tmp = tmp->next; \
    } \
    result = tmp; /* 把结果通过指针返回给外部变量 */ \
} while(0)

#define FIND_RECORD_BY_PAT(rType, head, pid, ret,siz)do{\
    rType* tmp=(head->next);\
    int p=0;\
    while (tmp != NULL) {\
        if(tmp->patId==pid && p < MAX_REC_CNT){\
            ret[p++]=tmp;\
        }\
        tmp=tmp->next;\
    }\
    siz=p;\
}while(0)

short GetGlobalValidRRId();

#define GET_VALID_ID(rType,head,result)do{\
    rType* now=NULL;\
    bool getValid = false;\
    for(short i=1;i<=9999;i++){\
        FIND_RECORD(rType, head, i, now);\
        if (now == NULL) {\
            result = i;\
            getValid = true;\
            break;\
        }\
    }\
    if (!getValid)result = -1;\
}while(0)

/// <summary>
/// 挂号时调用
/// </summary>
/// <param name="pID">患者ID</param>
/// <param name="dID">医生ID</param>
/// <param name="RegisterState">挂号状态</param>
/// <param name="regTime">预约时间</param>
/// <param name="recTim">记录时间</param>
/// <returns>返回创建的挂号记录，失败返回NULL</returns>
RR* AddRR(short pID, short dID, int RegisterState, time_t regTime, time_t recTim);

/// <summary>
/// 看病时调用
/// </summary>
/// <param name="pID">患者ID</param>
/// <param name="dID">医生ID</param>
/// <param name="result">诊断结果</param>
/// <param name="needHos">是否需要住院</param>
/// <param name="recTim">记录时间</param>
/// <returns>返回创建的问诊记录，失败返回NULL</returns>
CR* AddCR(short pID, short dID, short rrID, char* result, bool needHos, time_t recTim);

/// <summary>
/// 检查时调用
/// </summary>
/// <param name="pID">患者ID</param>
/// <param name="dID">医生ID</param>
/// <param name="item">检查项目</param>
/// <param name="result">检查结果</param>
/// <param name="CRID">关联的问诊记录ID</param>
/// <param name="recTim">记录时间</param>
/// <returns>返回创建的检查记录，失败返回NULL</returns>
ER* AddER(short pID, short dID, char* item, char* result, short CRID, time_t recTim);

/// <summary>
/// 住院时调用
/// </summary>
/// <param name="pID">患者ID</param>
/// <param name="dID">医生ID（无则为-1）</param>
/// <param name="wardId">病房ID</param>
/// <param name="daysOfAdmit">住院天数</param>
/// <param name="CRID">关联的问诊记录ID</param>
/// <param name="recTim">记录时间</param>
/// <returns>返回创建的住院记录，失败返回NULL</returns>
AR* AddAR(short pID, short dID, short wardId, int daysOfAdmit, short CRID, time_t recTim);

/// <summary>
/// 出院时调用
/// </summary>
/// <param name="pID">患者ID</param>
/// <param name="dID">医生ID</param>
/// <param name="recTim">出院时间</param>
/// <returns>返回创建的出院记录，失败返回NULL</returns>
DR* AddDR(short pID, short dID, time_t recTim);

/// <summary>
/// 开处方时调用
/// </summary>
/// <param name="pID">患者ID</param>
/// <param name="dID">医生ID</param>
/// <param name="medList">药品ID列表</param>
/// <param name="medCntList">药品数量列表</param>
/// <param name="medCnt">药品总种类数</param>
/// <param name="CRID">关联的问诊记录ID</param>
/// <param name="recTim">开方时间</param>
/// <returns>返回创建的处方记录，失败返回NULL</returns>
MR* AddMR(short pID, short dID, short* medList, int* medCntList, int medCnt, short CRID, time_t recTim);

int FindRRByPat(short Pid, RR** ret);

int FindCRByPat(short Pid, CR** ret);

int FindERByPat(short Pid, ER** ret);

int FindARByPat(short Pid, AR** ret);

int FindDRByPat(short Pid, DR** ret);

int FindMRByPat(short Pid, MR** ret);

int FindRRByDoc(short Did, RR** ret);

CR* FindCRByID(short id);
CR* FindCRByRR(RR* rr);
int FindERByCR(CR* cr, ER** ret);
AR* FindARByCR(CR* cr);
MR* FindMRByCR(CR * cr);

void PrintRR(RR* r, bool divStyle);

void PrintCR(CR* r, bool divStyle);

void PrintER(ER* r, bool divStyle);

void PrintAR(AR* r, bool divStyle);

void PrintDR(DR* r, bool divStyle);

void PrintMR(MR* r, bool divStyle);

void PrintAllRec();
void PrintAllRR(int pID);
void PrintAllCR(int pID);
void PrintAllER(int pID);
void PrintERByCR(CR* cr);
void PrintAllAR(int pID);
void PrintAllDR(int pID);
void PrintAllMR(int pID);

//bool ModifyRR(short Rid);
//
//bool ModifyCR(short Rid);
//
//bool ModifyER(short Rid);
//
//bool ModifyAR(short Rid);
//
//bool ModifyDR(short Rid);
//
//bool ModifyMR(short Rid);

// 删除各类记录，返回 true 表示成功
bool DeleteRR(short id);
bool DeleteCR(short id);
bool DeleteER(short id);
bool DeleteAR(short id);
bool DeleteDR(short id);
bool DeleteMR(short id);
