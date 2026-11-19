#include <windows.h>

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

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void GetStringByRowId(int rowId, unsigned int key, std::wstring* out);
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
