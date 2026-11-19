namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    void operator=(const wstring& other);
    int pad[7];
};
template<class T> class vector {
public:
    vector(void* other);
    ~vector();
    int pad[4];
};
}

class CDataArrays {
public:
    CDataArrays();
    CDataArrays(const CDataArrays& other);
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent(const CScriptEvent& other);
    virtual ~CScriptEvent();
    static void InitStaticOnce();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

// FUNCTION: 0x0069CB10
CScriptEvent::CScriptEvent(const CScriptEvent& other) : CDataArrays(other), type(other.type), creator(other.creator), target(other.target)
{
    resourceNames = 0;
    attachedPointers = 0;
    if (other.resourceNames != 0) {
        resourceNames = new std::vector<std::wstring>(other.resourceNames);
    }
    if (other.attachedPointers != 0) {
        attachedPointers = new std::vector<unsigned int>(other.attachedPointers);
    }
}
