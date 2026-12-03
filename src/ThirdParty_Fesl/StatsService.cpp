// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/RankingService.h"
extern char DAT_00C1DA02;
extern void *DAT_00BF1354;
extern void *DAT_00BF1AA4;
extern const char *DAT_00BF1AA8;
extern int DAT_00BF1AAC;
extern void *DAT_00BF1AB0;
extern const char *DAT_00BF1AB4;
extern int DAT_00BF1AB8;
extern void *DAT_00BF1AC8;
extern const char *DAT_00BF1ACC;
extern int DAT_00BF1AD0;
extern void *DAT_00BF1ABC;
extern const char *DAT_00BF1AC0;
extern int DAT_00BF1AC4;
extern void *DAT_00BF1AD4;
extern const char *DAT_00BF1AD8;
extern int DAT_00BF1ADC;
extern void *DAT_00BF1AE0;
extern const char *DAT_00BF1AE4;
extern int DAT_00BF1AE8;
extern void *DAT_00BF1AEC;
extern const char *DAT_00BF1AF0;
extern int DAT_00BF1AF4;
extern void *DAT_00BF1AF8;
extern const char *DAT_00BF1AFC;
extern int DAT_00BF1B00;
extern void *DAT_00BF1B04;
extern const char *DAT_00BF1B08;
extern int DAT_00BF1B0C;
extern void *DAT_00BF1B10;
extern const char *DAT_00BF1B14;
extern int DAT_00BF1B18;

// FUNCTION: 0x004231C0
void Fesl::RankingService::FUN_004231C0()
{
    if (!DAT_00C1DA02)
    {
        DAT_00BF1AA4 = DAT_00BF1354;
        DAT_00BF1AA8 = "UpdateStats";
        DAT_00BF1AAC = 0;
        DAT_00BF1AB0 = DAT_00BF1354;
        DAT_00BF1AB4 = "GetStats";
        DAT_00BF1AB8 = 0;
        DAT_00BF1AC8 = DAT_00BF1354;
        DAT_00BF1ACC = "GetStatsForOwners";
        DAT_00BF1AD0 = 0;
        DAT_00BF1ABC = DAT_00BF1354;
        DAT_00BF1AC0 = "GetRankedStats";
        DAT_00BF1AC4 = 0;
        DAT_00BF1AD4 = DAT_00BF1354;
        DAT_00BF1AD8 = "GetRankedStatsForOwners";
        DAT_00BF1ADC = 0;
        DAT_00BF1AE0 = DAT_00BF1354;
        DAT_00BF1AE4 = "GetTopN";
        DAT_00BF1AE8 = 0;
        DAT_00BF1AEC = DAT_00BF1354;
        DAT_00BF1AF0 = "GetTopNAndMe";
        DAT_00BF1AF4 = 0;
        DAT_00BF1AF8 = DAT_00BF1354;
        DAT_00BF1AFC = "GetTopNAndStats";
        DAT_00BF1B00 = 0;
        DAT_00BF1B04 = DAT_00BF1354;
        DAT_00BF1B08 = "GetDateRange";
        DAT_00BF1B0C = 0;
        DAT_00BF1B10 = DAT_00BF1354;
        DAT_00BF1B14 = "TransactionException";
        DAT_00BF1B18 = 0;
        DAT_00C1DA02 = 1;
    }
}

char DAT_00C1DA02;
void *DAT_00BF1354 = (void *)"rank";
void *DAT_00BF1AA4 = (void *)"";
int DAT_00BF1AAC;
void *DAT_00BF1AB0 = (void *)"";
int DAT_00BF1AB8;
void *DAT_00BF1AC8 = (void *)"";
int DAT_00BF1AD0;
void *DAT_00BF1ABC = (void *)"";
int DAT_00BF1AC4;
void *DAT_00BF1AD4 = (void *)"";
int DAT_00BF1ADC;
void *DAT_00BF1AE0 = (void *)"";
int DAT_00BF1AE8;
void *DAT_00BF1AEC = (void *)"";
int DAT_00BF1AF4;
void *DAT_00BF1AF8 = (void *)"";
int DAT_00BF1B00;
void *DAT_00BF1B04 = (void *)"";
int DAT_00BF1B0C;
void *DAT_00BF1B10 = (void *)"";
const char *DAT_00BF1B14;
int DAT_00BF1B18;
