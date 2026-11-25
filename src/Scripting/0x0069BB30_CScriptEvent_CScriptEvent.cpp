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
    CScriptEvent(const CDataArrays& dataArrays);
    virtual ~CScriptEvent();
    static void InitStaticOnce();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

// FUNCTION: 0x0069BB30
CScriptEvent::CScriptEvent(const CDataArrays& dataArrays) : CDataArrays(dataArrays), type(0), creator(0xffffffff), target(0xffffffff)
{
    resourceNames = 0;
    attachedPointers = 0;
}
