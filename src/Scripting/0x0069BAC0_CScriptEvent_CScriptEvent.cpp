namespace std {
class wstring {
public:
    wstring();
    void operator=(const wstring& other);
    int pad[7];
};
}

#include "CDataArrays.h"


class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    static void InitStaticOnce();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

// FUNCTION: 0x0069BAC0
CScriptEvent::CScriptEvent() : type(0), creator(0xffffffff), target(0xffffffff)
{
    resourceNames = 0;
    attachedPointers = 0;
    InitStaticOnce();
}
