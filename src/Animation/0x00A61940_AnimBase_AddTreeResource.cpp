#include <windows.h>
#include <new>

namespace std {
    class wstring {
    public:
        int pad[7];
        wstring(const wchar_t* s);
        ~wstring();
    };
    template<class T> class vector {
    public:
        int pad[4];
        void push_back(const T& v);
    };
}

namespace Multithreading {
    class Mutex { public: int pad[8]; };
    class ScopedLock {
    public:
        int pad[2];
        ScopedLock(void* mutex, bool lockNow);
        ~ScopedLock();
    };
    template<class T> class SynchSafePointer {
    public:
        int data[2];
        void CopyFrom(const SynchSafePointer& ref);
        __forceinline SynchSafePointer(const SynchSafePointer& ref) { CopyFrom(ref); }
        void Release();
        ~SynchSafePointer() { Release(); }
    };
}

class Stub { public: int* GetDword_0x0(); };

void* operator_new(unsigned int size);

class StringList {
public:
    int pad[4];
    bool Contains(const std::wstring& s);
};

class StringMap {
public:
    int pad[0x2c / 4];
    unsigned char Insert(const std::wstring& key, const unsigned int& value);
    void** FUN_006003E0(const std::wstring& key);
};

class TreeRecord {
public:
    int a, b, c;
    unsigned char d, e;
    __forceinline TreeRecord() : a(0), b(0), c(0), d(0), e(0) {}
};

class ModelHandle {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18(Multithreading::SynchSafePointer<int>);
};

class AnimModel {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual ModelHandle* vf4C();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x38 - 0x1C];
    StringMap treeRecords;
    std::vector<std::wstring> treeNames;
    char pad3[0xF4 - 0x64 - 0x10];
    Multithreading::Mutex mutex;

    bool AddTreeResource(Multithreading::SynchSafePointer<int> treeRef);
};

// FUNCTION: 0x00A61940
bool AnimBase::AddTreeResource(Multithreading::SynchSafePointer<int> treeRef)
{
    Multithreading::ScopedLock lock(&mutex, true);
    wchar_t* s = *(wchar_t**)((char*)((Stub*)&treeRef)->GetDword_0x0() + 0x14);
    bool missing;
    { std::wstring name(s); missing = !((StringList*)&treeNames)->Contains(name); }
    if (missing) {
        TreeRecord* rec = new TreeRecord;
        {
            std::wstring name(s);
            treeRecords.Insert(name, *(unsigned int*)&rec);
        }
        {
            std::wstring name(s);
            treeNames.push_back(name);
        }
    }
    TreeRecord* rec2;
    {
        std::wstring name(s);
        void** slot = treeRecords.FUN_006003E0(name);
        rec2 = (TreeRecord*)*slot;
    }
    rec2->c |= 1;
    AnimModel* m = modelLods->currentModel;
    if (m != 0) {
        ModelHandle* h = m->vf4C();
        if (h != 0) {
            if (h->vf18(treeRef)) {
                return true;
            }
        }
    }
    return false;
}
