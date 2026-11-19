class ECMemory {
public:
    static void Free(void* p);
};

namespace std {
template<class T> class vector {
public:
    void _Tidy();
    ~vector();
    int pad[4];
};

class wstring {
public:
    wstring();
    ~wstring();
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
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

// FUNCTION: 0x0069C720
CScriptEvent::~CScriptEvent()
{
    std::vector<void*>* ap = (std::vector<void*>*)attachedPointers;
    if (ap != 0) {
        ap->_Tidy();
        ECMemory::Free(ap);
        attachedPointers = 0;
    }
    std::vector<std::wstring>* rn = (std::vector<std::wstring>*)resourceNames;
    if (rn != 0) {
        rn->~vector();
        ECMemory::Free(rn);
        resourceNames = 0;
    }
}
