#include "SmartData/Attribute.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();




class CCArea;

class CCObject {
public:
    CCArea* Area();
};

class CVirtualMachine {
public:
    int RunScript(std::wstring* name, void* obj, int flag, int timeout);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoApp {
public:
    void* GetControlledCreature();
    bool RunScriptOnControlledCreature(std::wstring* scriptName);
};

// FUNCTION: 0x005D6B50
bool CClientExoApp::RunScriptOnControlledCreature(std::wstring* scriptName)
{
    int attr = -1;
    bool result = false;
    std::wstring local(*scriptName);
    CCObject* obj = (CCObject*)GetControlledCreature();
    int flag;
    if (obj != 0) {
        attr = (int)reinterpret_cast<SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(reinterpret_cast<char*>(obj) + 4)->Get();
        flag = 1;
        CCArea* area = obj->Area();
        if (area == 0) {
            flag = 0;
        }
    } else {
        flag = 0;
    }
    int r = g_VirtualMachine->RunScript(&local, (void*)attr, flag, -1);
    if (r == 1) {
        result = true;
    }
    return result;
}
