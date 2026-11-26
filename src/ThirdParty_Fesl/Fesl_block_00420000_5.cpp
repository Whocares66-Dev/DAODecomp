#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)

extern void* DAT_00bf1178;
extern void* DAT_00bf1840; extern const char* DAT_00bf1844; extern int DAT_00bf1848;
extern void* DAT_00bf184c; extern const char* DAT_00bf1850; extern int DAT_00bf1854;
extern void* DAT_00bf1858; extern const char* DAT_00bf185c; extern int DAT_00bf1860;
extern void* DAT_00bf1864; extern const char* DAT_00bf1868; extern int DAT_00bf186c;
extern void* DAT_00bf1870; extern const char* DAT_00bf1874; extern int DAT_00bf1878;
extern void* DAT_00bf187c; extern const char* DAT_00bf1880; extern int DAT_00bf1884;
extern bool DAT_00c1d9f2;
extern unsigned char DAT_00C1D9FA;
extern void* DAT_00BF12A8;
extern void* DAT_00BF1924;
extern const char* DAT_00BF1928;
extern int DAT_00BF192C;
extern void* DAT_00BF1930;
extern const char* DAT_00BF1934;
extern int DAT_00BF1938;
extern void* DAT_00BF193C;
extern const char* DAT_00BF1940;
extern int DAT_00BF1944;
extern void* DAT_00BF1948;
extern const char* DAT_00BF194C;
extern int DAT_00BF1950;
extern void* DAT_00BF1954;
extern const char* DAT_00BF1958;
extern int DAT_00BF195C;
extern void* DAT_00BF1960;
extern const char* DAT_00BF1964;
extern int DAT_00BF1968;
extern void* DAT_00BF196C;
extern const char* DAT_00BF1970;
extern int DAT_00BF1974;
extern void* DAT_00BF1978;
extern const char* DAT_00BF197C;
extern int DAT_00BF1980;
extern void* DAT_00BF1984;
extern const char* DAT_00BF1988;
extern int DAT_00BF198C;
extern void* DAT_00BF1990;
extern const char* DAT_00BF1994;
extern int DAT_00BF1998;
extern void* DAT_00BF199C;
extern const char* DAT_00BF19A0;
extern int DAT_00BF19A4;
extern void* DAT_00BF19A8;
extern const char* DAT_00BF19AC;
extern int DAT_00BF19B0;
extern void* DAT_00BF19B4;
extern const char* DAT_00BF19B8;
extern int DAT_00BF19BC;
extern void* DAT_00BF19C0;
extern const char* DAT_00BF19C4;
extern int DAT_00BF19C8;
extern void* DAT_00BF19CC;
extern const char* DAT_00BF19D0;
extern int DAT_00BF19D4;
extern void* DAT_00BF19D8;
extern const char* DAT_00BF19DC;
extern int DAT_00BF19E0;
extern void* DAT_00BF19E4;
extern const char* DAT_00BF19E8;
extern int DAT_00BF19EC;
extern char DAT_00C1DA02;
extern void* DAT_00BF1354;
extern void* DAT_00BF1AA4;
extern const char* DAT_00BF1AA8;
extern int DAT_00BF1AAC;
extern void* DAT_00BF1AB0;
extern const char* DAT_00BF1AB4;
extern int DAT_00BF1AB8;
extern void* DAT_00BF1AC8;
extern const char* DAT_00BF1ACC;
extern int DAT_00BF1AD0;
extern void* DAT_00BF1ABC;
extern const char* DAT_00BF1AC0;
extern int DAT_00BF1AC4;
extern void* DAT_00BF1AD4;
extern const char* DAT_00BF1AD8;
extern int DAT_00BF1ADC;
extern void* DAT_00BF1AE0;
extern const char* DAT_00BF1AE4;
extern int DAT_00BF1AE8;
extern void* DAT_00BF1AEC;
extern const char* DAT_00BF1AF0;
extern int DAT_00BF1AF4;
extern void* DAT_00BF1AF8;
extern const char* DAT_00BF1AFC;
extern int DAT_00BF1B00;
extern void* DAT_00BF1B04;
extern const char* DAT_00BF1B08;
extern int DAT_00BF1B0C;
extern void* DAT_00BF1B10;
extern const char* DAT_00BF1B14;
extern int DAT_00BF1B18;
void operator delete(void*);

// The declaring class is unknown; keep it unnamed rather than invent a class name.
static struct {
    // Tests whether the indexed byte at offset 0x9c is nonzero.

// From src/ThirdParty_Fesl/0x00420BA0_FUN_00420BA0.cpp
// FUNCTION: 0x00420BA0
    int FUN_00420BA0(int index) {
        return 0 < ((unsigned char*)this)[index + 0x9c];
    }
} feslObject;
int EmitFunction(int index) { return feslObject.FUN_00420BA0(index); }

// From src/ThirdParty_Fesl/0x00422740_FUN_00422740.cpp
// FUNCTION: 0x00422740
void FUN_00422740() {
 if (!DAT_00c1d9f2) {
  DAT_00bf1840 = DAT_00bf1178; DAT_00bf1844 = "Hello"; DAT_00bf1848 = 0;
  DAT_00bf184c = DAT_00bf1178; DAT_00bf1850 = "Ping"; DAT_00bf1854 = 0;
  DAT_00bf1858 = DAT_00bf1178; DAT_00bf185c = "Goodbye"; DAT_00bf1860 = 0;
  DAT_00bf1864 = DAT_00bf1178; DAT_00bf1868 = "Suicide"; DAT_00bf186c = 0;
  DAT_00bf1870 = DAT_00bf1178; DAT_00bf1874 = "MemCheck"; DAT_00bf1878 = 0;
  DAT_00bf187c = DAT_00bf1178; DAT_00bf1880 = "GetPingSites"; DAT_00bf1884 = 0;
  DAT_00c1d9f2 = true;
 }
}

// From src/ThirdParty_Fesl/0x00422F20_FUN_00422F20.cpp
// FUNCTION: 0x00422F20
void FUN_00422F20() {
 if (!DAT_00C1D9FA) {
  DAT_00BF1924 = DAT_00BF12A8;
  DAT_00BF1928 = "GetSessionId";
  DAT_00BF192C = 0;
  DAT_00BF1930 = DAT_00BF12A8;
  DAT_00BF1934 = "StartReport";
  DAT_00BF1938 = 0;
  DAT_00BF193C = DAT_00BF12A8;
  DAT_00BF1940 = "AddGameSummary";
  DAT_00BF1944 = 0;
  DAT_00BF1948 = DAT_00BF12A8;
  DAT_00BF194C = "AddTeamInfo";
  DAT_00BF1950 = 0;
  DAT_00BF1954 = DAT_00BF12A8;
  DAT_00BF1958 = "AddPlayerInfo";
  DAT_00BF195C = 0;
  DAT_00BF1960 = DAT_00BF12A8;
  DAT_00BF1964 = "AddGameEvents";
  DAT_00BF1968 = 0;
  DAT_00BF196C = DAT_00BF12A8;
  DAT_00BF1970 = "AddGameData";
  DAT_00BF1974 = 0;
  DAT_00BF1978 = DAT_00BF12A8;
  DAT_00BF197C = "AddStats";
  DAT_00BF1980 = 0;
  DAT_00BF1984 = DAT_00BF12A8;
  DAT_00BF1988 = "AddAchievements";
  DAT_00BF198C = 0;
  DAT_00BF1990 = DAT_00BF12A8;
  DAT_00BF1994 = "EndReport";
  DAT_00BF1998 = 0;
  DAT_00BF199C = DAT_00BF12A8;
  DAT_00BF19A0 = "GetGameHistory";
  DAT_00BF19A4 = 0;
  DAT_00BF19A8 = DAT_00BF12A8;
  DAT_00BF19AC = "GetGameSummary";
  DAT_00BF19B0 = 0;
  DAT_00BF19B4 = DAT_00BF12A8;
  DAT_00BF19B8 = "GetPlayerInfo";
  DAT_00BF19BC = 0;
  DAT_00BF19C0 = DAT_00BF12A8;
  DAT_00BF19C4 = "GetTeamInfo";
  DAT_00BF19C8 = 0;
  DAT_00BF19CC = DAT_00BF12A8;
  DAT_00BF19D0 = "GetGameData";
  DAT_00BF19D4 = 0;
  DAT_00BF19D8 = DAT_00BF12A8;
  DAT_00BF19DC = "GetGameEvents";
  DAT_00BF19E0 = 0;
  DAT_00BF19E4 = DAT_00BF12A8;
  DAT_00BF19E8 = "GameSummaryUpdateState";
  DAT_00BF19EC = 0;
  DAT_00C1D9FA = 1;
 }
}

// From src/ThirdParty_Fesl/0x004231C0_FUN_004231C0.cpp
// FUNCTION: 0x004231C0
void FUN_004231C0() {
 if (!DAT_00C1DA02) {
  DAT_00BF1AA4 = DAT_00BF1354; DAT_00BF1AA8 = "UpdateStats"; DAT_00BF1AAC = 0;
  DAT_00BF1AB0 = DAT_00BF1354; DAT_00BF1AB4 = "GetStats"; DAT_00BF1AB8 = 0;
  DAT_00BF1AC8 = DAT_00BF1354; DAT_00BF1ACC = "GetStatsForOwners"; DAT_00BF1AD0 = 0;
  DAT_00BF1ABC = DAT_00BF1354; DAT_00BF1AC0 = "GetRankedStats"; DAT_00BF1AC4 = 0;
  DAT_00BF1AD4 = DAT_00BF1354; DAT_00BF1AD8 = "GetRankedStatsForOwners"; DAT_00BF1ADC = 0;
  DAT_00BF1AE0 = DAT_00BF1354; DAT_00BF1AE4 = "GetTopN"; DAT_00BF1AE8 = 0;
  DAT_00BF1AEC = DAT_00BF1354; DAT_00BF1AF0 = "GetTopNAndMe"; DAT_00BF1AF4 = 0;
  DAT_00BF1AF8 = DAT_00BF1354; DAT_00BF1AFC = "GetTopNAndStats"; DAT_00BF1B00 = 0;
  DAT_00BF1B04 = DAT_00BF1354; DAT_00BF1B08 = "GetDateRange"; DAT_00BF1B0C = 0;
  DAT_00BF1B10 = DAT_00BF1354; DAT_00BF1B14 = "TransactionException"; DAT_00BF1B18 = 0;
  DAT_00C1DA02 = 1;
 }
}

// From src/ThirdParty_Fesl/0x00423E80_FUN_00423E80.cpp
// FUNCTION: 0x00423E80
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x00423FE0_FUN_00423FE0.cpp
// FUNCTION: 0x00423FE0
unsigned int __fastcall FUN_00423FE0(const unsigned int* value)
{
    return (value[1] >> 1) & 1;
}
