#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeForest.h"  // verified class header (tools/adopt.py)
class VirtualSink { public: virtual void vf00(); virtual void vf04(); virtual void vf02(int count); };
class Obj5F0 { public: virtual ~Obj5F0(); virtual void vf04(); virtual void vf08(VirtualSink*,void*,int); };
namespace Graphics {
class GraphicsDriver { public:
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
virtual void* LockBuffer(void*, int, int, unsigned);
virtual void UnlockBuffer(void*);
};
}
class CoreRange {
public:
    int unk0;
    int* first;
    int* last;
    int* capacity;
    template<class T> __declspec(noinline) void GetVectorRange(T** begin, T** end);
};

template<class T> __declspec(noinline) void CoreRange::GetVectorRange(T** begin, T** end) {
    if (first != last) { *begin = (T*)first; *end = (T*)last; }
    else { *begin = 0; *end = 0; }
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    static D3DGraphicsDriverManager* Get();
};
}

namespace GraphicsStructures {
__declspec(noinline) void SpeedTreeInstance::WriteBillboardLod(void* vertices)
{
    float* v = (float*)vertices;
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}

 }
class SpeedTreeForest {
public:
    typedef GraphicsStructures::SpeedTreeForest::ModelGroup ModelGroup;
    unsigned int GetModelGroupCount();
    ModelGroup* GetModelGroupAt(unsigned int index);
    void DrawBillboards(void* context, bool perFrame);
    char pad0[0x30];
    int unk30;
    char pad1[0x5E0 - 0x34];
    void* unk5E0;
    void* unk5E4;
    VirtualSink* sink;
    char pad2[4];
    Obj5F0* unk5F0;
};

extern bool g_captureMovie;
extern bool g_inUmbraDepthPass;

// FUNCTION: 0x00532A50
void SpeedTreeForest::DrawBillboards(void* context, bool perFrame)
{
    if (g_captureMovie) {
        return;
    }
    if (g_inUmbraDepthPass) {
        return;
    }
    if (this->sink == 0) {
        return;
    }
    int count = 0;
    if (perFrame) {
        for (unsigned int i = 0; i < GetModelGroupCount(); ++i) {
            ModelGroup* g = GetModelGroupAt(i);
            if (*(unsigned char*)((char*)g->model + 0xD58) == 0) {
                count += (((CoreRange*)&g->thirdList)->first == 0) ? 0 : (((CoreRange*)&g->thirdList)->last - ((CoreRange*)&g->thirdList)->first);
            }
        }
        if (count > 0) {
            D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
            if (this->unk5E4 != 0) {
                unsigned short* out = (unsigned short*)dev->LockBuffer( this->unk5E4, 0, count * 12, 1);
                int ib = (int)dev->LockBuffer( this->unk5E0, 0, 0, 1);
                for (unsigned int k = 0; k < GetModelGroupCount(); ++k) {
                    ModelGroup* g = GetModelGroupAt(k);
                    if (*(unsigned char*)((char*)g->model + 0xD58) == 0) {
                        GraphicsStructures::SpeedTreeInstance** begin;
                        GraphicsStructures::SpeedTreeInstance** end;
                        ((CoreRange*)&g->thirdList)->GetVectorRange(&begin, &end);

                        GraphicsStructures::SpeedTreeInstance** pEnd = end;
                        while (begin < pEnd) {
                            unsigned short v = (*begin)->billboardId;
                            *out++ = v;
                            *out++ = v + 1;
                            *out++ = v + 2;
                            *out++ = v;
                            *out++ = v + 2;
                            *out++ = v + 3;
                            (*begin)->WriteBillboardLod((void*)((unsigned int)v * 0x50 + ib));
                            ++begin;
                        }

                    }
                }
                dev->UnlockBuffer( this->unk5E0);
                dev->UnlockBuffer( this->unk5E4);
            }
        }
    }
    else {
        count = this->unk30;
    }
    if (0 < count) {
        sink->vf02(count * 6);
        unk5F0->vf08(sink, context, 1);
    }
}
