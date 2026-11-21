#include "CRules.h"
namespace std {
class wstring {
public:
    wchar_t buf[8]; int pad[3];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    wstring& operator=(const wstring& other);
    ~wstring();
};
}
class CDataArrays { public: int GetObject(unsigned int); int GetInteger(unsigned int); };
class CCItem { public: std::wstring GetIconName(); };
class CClientExoApp { public: CCItem* GetItemById(unsigned int); };
extern CRules* g_rules;
extern CClientExoApp* g_clientExoApp;
class Command {
public:
    unsigned short sequence; unsigned char type; CDataArrays* data;
    int signalComplete, isStatic, playerIssued;
    std::wstring GetIconName();
};
// FUNCTION: 0x00743B20
std::wstring Command::GetIconName() {
    unsigned char flag = 0;

    g_rules->GetBool(0x5e, type, 0x749a882a, &flag);
    if (flag) {
    std::wstring result(L"");
    if (type == 0x19) {
        if (data) {
            CClientExoApp* app = g_clientExoApp;
            CCItem* item = app->GetItemById(data->GetObject(1));
            if (item) result = item->GetIconName();
            else { int v = data->GetInteger(0); g_rules->GetString(1, v, 0xbcddb871, &result); }
        }
    } else g_rules->GetString(0x5e, type, 0xbcddb871, &result);
    return result;
    }
    return std::wstring(L"");
}



