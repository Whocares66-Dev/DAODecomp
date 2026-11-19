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
    virtual int Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    static void InitStaticOnce();
    int Equals(const void* other);
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

// FUNCTION: 0x0069BBA0
int CScriptEvent::Equals(const void* other)
{
    const CScriptEvent* o = (const CScriptEvent*)other;
    if (type != o->type) return 0;
    if (creator != o->creator) return 0;
    if (target != o->target) return 0;
    return CDataArrays::Equals(other);
}
