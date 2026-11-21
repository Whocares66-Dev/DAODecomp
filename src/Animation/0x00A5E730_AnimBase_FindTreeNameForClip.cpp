#include <windows.h>

namespace std {
    class wstring { public: int pad[7]; };
}

namespace ECBase {
    class ECString;
    template<class T> class ECDynArray { public: static int s_default; };
}

#include <Multithreading/ScopedLock.h>

class Core {
public:
    int unk0;
    std::wstring* first;
    std::wstring* last;
    int unk1;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline void* At(unsigned int i) {
        std::wstring* begin = (std::wstring* volatile&)first;
        unsigned int count = begin == 0 ? 0 : (unsigned int)(last - begin);
        if (i < count) return (std::wstring* volatile&)first + i;
        return &ECBase::ECDynArray<ECBase::ECString>::s_default;
    }
    template<class T> T* VectorAtOrEmpty(unsigned int index);
};

class AnimModelBase {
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
    virtual AnimModelBase* vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual bool vf80(const ECBase::ECString* clip, void* name);
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModelBase* currentModel;
};

template<class T> class WStringMap {
public:
    void** FUN_006003E0(void* key);
    int pad[11];
};

class AnimBase {
public:
    int pad0[6];
    AnimModelLods* modelLods;
    int pad1[(0x38 - 0x1c) / 4];
    WStringMap<void*> treeRecords;
    Core treeNames;
    int pad2[(0xF4 - 0x74) / 4];
    Multithreading::Mutex mutex;

    void* FindTreeNameForClip(const ECBase::ECString* clipName);
};

// FUNCTION: 0x00A5E730
void* AnimBase::FindTreeNameForClip(const ECBase::ECString* clipName)
{
    void* found = 0;
    AnimModelBase* cur = modelLods->currentModel;
    AnimModelBase* m = 0;
    if (cur && (m = cur->vf4C())) {
    Multithreading::ScopedLock lock(&mutex, true);
    unsigned int i = 0;
    Core* names = &treeNames;
    for (; i < names->size(); ++i) {
        unsigned char* r = *(unsigned char**)treeRecords.FUN_006003E0(names->At(i));
        if (r == 0 || r[0xc] == 0) {
            if (m->vf80(clipName, names->At(i))) {
                found = names->VectorAtOrEmpty<std::wstring>(i);
                break;
            }
        }

    }
    }
    return found;
}
