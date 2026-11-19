namespace std {
class wstring {
public:
    wstring();
    void operator=(const wstring& other);
    int pad[7];
};
}

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
};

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
