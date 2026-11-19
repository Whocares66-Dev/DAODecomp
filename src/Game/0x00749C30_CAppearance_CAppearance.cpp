namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    T* ptr;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class CAppearance {
public:
    virtual ~CAppearance();
    virtual int ReadFields(void* a, void* b, void* c);
    virtual int LoadFromStruct(void* saveStruct);
    virtual void SaveToStruct(void* saveStruct);
    char pad0[0x58];
    bool loaded;                              // +0x5C
    char pad1[0x6C - 0x5D];
    std::wstring tintName;                    // +0x6C
    char pad2[0x1C8 - 0x6C - sizeof(std::wstring)];
    std::wstring headMorphName;               // +0x1C8
    Multithreading::SynchSafePointer<int> morphRef;  // +0x1E4
};

// FUNCTION: 0x00749C30
CAppearance::~CAppearance()
{
    loaded = false;
}
