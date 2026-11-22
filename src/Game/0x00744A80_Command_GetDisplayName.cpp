// Candidate for 0x00744A80 Command::GetDisplayName. Check: python tools/daocheck.py <this file>

#include "CRules.h"
extern CRules* g_rules;

class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t small[8];
        const wchar_t* ptr;
    } u;
    int unk14;
    unsigned int capacity;
    wstring();
    wstring(const char*);
    ~wstring();
    wstring operator+(const wchar_t* rhs) const;
    wstring operator+(const wstring& rhs) const;
    const wchar_t* c_str() const {
        return capacity >= 8 ? u.ptr : u.small;
    }
};
wstring operator+(const wchar_t* lhs, const wstring& rhs);
}



class LocString {
public:
    int unk0, stringId;
    std::wstring text;
    int unk24;
    LocString();
    LocString(unsigned int stringId);
    LocString(const wchar_t* s);
};

class Command {
public:
    unsigned short sequence;
    unsigned char type;
    CDataArrays* data;
    int signalComplete;
    int isStatic;
    int playerIssued;

    LocString GetDisplayName();
};

// FUNCTION: 0x00744A80
LocString Command::GetDisplayName() {
    unsigned int stringId;
    unsigned char hasName = 0;
    g_rules->GetBool(0x5e, type, 0x749a882a, &hasName);
    if (hasName) {
        if (type == 0x19 && (stringId = 0, data)) {
            unsigned int row = data->GetInteger(0);
            g_rules->GetInt(1, row, 0x3273f70d, (int*)&stringId);
            if (stringId != 0) return LocString(stringId);
            std::wstring a;
            g_rules->GetString(1, row, 0xb49ca166, &a);
            return LocString((L"?(" + a + L")").c_str());
        } else {
            unsigned int id2 = 0;
            g_rules->GetInt(0x5e, type, 0x406341be, (int*)&id2);
            if (id2 != 0) return LocString(id2);
            std::wstring d;
            g_rules->GetString(0x5e, type, 0xb49ca166, &d);
            return LocString((std::operator+(L"?(", d) + ")").c_str());
        }
    }
    return LocString();
}
