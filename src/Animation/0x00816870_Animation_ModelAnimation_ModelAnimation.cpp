#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class Resources {
public:
    void Release();
    ~Resources() { Release(); }
    int pad;
};

class ECObj {
public:
    virtual ~ECObj() {}
};

class ModelAnimationArray {
public:
    ~ModelAnimationArray() {
        int* p = ptr;
        if (p != 0) {
            if (p[-1] != 0) {
                delete[] (ECObj*)p;
            } else {
                ::operator delete(p - 1);
            }
        }
    }
    int* ptr;
};

namespace Multithreading {
class SynchSafePointerListBase {
public:
    virtual bool IsUnreferenced();
    virtual int GetVectorByteSize_0x8();
    int pad[5];
};

template<class T>
class SynchSafePointerList {
public:
    ~SynchSafePointerList();
    int pad[1];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Animation {
class ModelAnimation : public Multithreading::SynchSafePointerList<ModelAnimation>, public Graphics::IMemoryFootprint, public virtual Multithreading::SynchSafePointerListBase {
public:
    virtual ~ModelAnimation();
    virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
    std::wstring name;
    char pad28[8];
    Resources r30;
    Resources r34;
    char pad38[0x10];
    ModelAnimationArray unk48;
    int unk4C;
};
}

// FUNCTION: 0x00816870
Animation::ModelAnimation::~ModelAnimation()
{
}
