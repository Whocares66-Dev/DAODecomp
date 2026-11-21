#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int size;
    int res;
    int pad;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    unsigned int Crc32();
};
}

class String {
public:
    ECBase::ECString ToLowerAscii();
};



class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules_data {
    int pad0;
    GdaStore* gdaStore;
};

struct CRules {
    CRules_data CRules_data;
};

extern CRules* g_rules;

class CCItem {
public:
    unsigned int GetStatColumnHash(int statId);
};

// FUNCTION: 0x007530A0
unsigned int CCItem::GetStatColumnHash(int statId)
{
    C2DASource* table = g_rules->CRules_data.gdaStore->FindTable(0x6d);
    unsigned int result = 0;
    if (table != 0) {
        std::wstring s;
        table->GetStringByRowId(statId, 0xb49ca166, &s);
        result = ((String*)&s)->ToLowerAscii().Crc32();
    }
    return result;
}
