#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    union { wchar_t buf[8]; int pad0[4]; };
    int pad1;
    int size;      // +0x14
    int pad2;
};

template<class T>
class vector {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    unsigned size() const { if (first == 0) return 0; return unsigned(last-first); }
    T& operator[](unsigned i) { T* p = first; if (i < size()) { _ReadWriteBarrier(); return p[i]; } return s_default; }
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    V& operator[](const K& key);
};
}

namespace EC {
class ChunkTile;

class __declspec(align(16)) ModelPlacement {
public:
    ModelPlacement(const ModelPlacement& src);
    ~ModelPlacement();
    void* operator=(void* other);
    char pad0[0xb0];
    std::wstring name;      // +0xb0
    char pad1[0x140 - 0xb0 - sizeof(std::wstring)];
};
}

struct ModelUse { std::wstring key; int a; int c; };

class IGraphicsStructure {
public:
    virtual void vf00(int flags);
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
    virtual void vf4C();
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
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual int vf164();
    virtual int vf168();
    virtual int vf16C();
};

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual IGraphicsStructure* vf0C(std::wstring* name);
};
}

namespace EC {
class CExteriorChunk {
public:
    int pad0[0x340 / 4];
    std::vector<ChunkTile*> chunks;
    void CountModelUses(void* counts);
};
}

__forceinline void StoreInt(char* p, int v) { *(volatile int*)p = v; }

// FUNCTION: 0x005CF5A0
void EC::CExteriorChunk::CountModelUses(void* counts)
{
    for (unsigned idx = 0; idx < chunks.size(); ++idx) {
        ModelPlacement* src = (ModelPlacement*)chunks[idx];
        if (src != 0) {
            EC::ModelPlacement local(*src);
            if (local.name.size == 0) {
                local.operator=((char*)src + 0x140);
                if (local.name.size == 0) {
                    IGraphicsStructure* g = GraphicsStructures::GraphicsStructuresManager::Get()->vf0C(&local.name);
                    if (g != 0) {
                        {
                        ModelUse use;
                        use.key = local.name;
                        *(volatile int*)&use.a = g->vf168();
                        *(volatile int*)&use.c = g->vf16C();
                        int* c1 = &((stdext::hash_map<std::wstring, int>*)counts)->operator[](use.key);
                        int* c2 = &((stdext::hash_map<std::wstring, int>*)counts)->operator[](use.key);
                        *c2 = *c1 + 1;
                        }
                        g->vf00(1);
                    }
                }
            }
        }

    }
}


