#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECDynArray.h"
#include <windows.h>
#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)

namespace Renderer {
class Renderer {
public:
    void SetClearColor(float* rgba);
};
}

namespace Stub {
void SetByte_0xBF7B74(bool value);
}

extern int g_streamingThreadId;
extern int g_emptyString;

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

namespace ECMemory {
unsigned int GetCurrentPoolId();
}

namespace Stub {
int ReturnMaxInt();
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void* slot2(int a1, int a2, int a3, int a4, int a5, const void* s1, const void* s2);
    virtual void slot3();
    virtual void* slot4(int a1, int a2, int maxInt, unsigned int poolId, int a3, int a4, int a5,
                        const void* s1, const void* s2, int zero);
};
}

typedef void* (__thiscall *Slot4Fn)(void* self, void* a1, void* a2, int maxInt, unsigned int poolId, int a3, int a4, int a5,
                                    const void* s1, const void* s2, int zero);

namespace Stub {
class Holder {
public:
    void* GetDword_0x0(int);
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace Renderer {
void* __stdcall GetViewState(int);
}

typedef void (__thiscall *VFnA)(void* self, void* a);
typedef void (__thiscall *VFnB)(void* self, void* a, void* b);

namespace GraphicsStructures {

unsigned int __cdecl GetVertexStride(void* elements);
}

void* __cdecl operator new[](unsigned int);

struct QuadEntry { void* buffer; int zero1, zero2; unsigned stride; };
namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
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
    virtual void* vf54(void* data, int size, int a, int b, int c, int d);
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void* vf64(void* data, int size, int a, int b, int c, int d);
    virtual void vf68();
    virtual void vf6C(void* handle);
};
}

// From src/Rendering/0x00527310_Eclipse_IGraphicsInternal_SetClearColor.cpp
// FUNCTION: 0x00527310
void Eclipse::IGraphicsInternal::SetClearColor(float* rgba)
{
    if (renderer != 0)
        renderer->SetClearColor(rgba);
}

// From src/Rendering/0x00527750_Eclipse_IGraphicsInternal_SetFlag_BF7B74.cpp
// FUNCTION: 0x00527750
void Eclipse::IGraphicsInternal::SetFlag_BF7B74(bool value)
{
    Stub::SetByte_0xBF7B74(value);
}

// From src/Rendering/0x00527EF0_Eclipse_IGraphicsInternal_CreateModelNode.cpp
// FUNCTION: 0x00527EF0
Graphics::IBaseObject* Eclipse::IGraphicsInternal::CreateModelNode(const ECBase::ECString& a1, const ECBase::ECString& a2, int a3, int a4, int a5)
{
    if (g_streamingThreadId != -1) {
        if (Multithreading::GetCurrentThreadId() == (unsigned int)g_streamingThreadId) {
            GraphicsStructures::GraphicsStructuresManager* m = GraphicsStructures::GraphicsStructuresManager::Get();
            int iVar1 = *(int*)m;
            int* slot = (int*)(iVar1 + 0x10);
            return (Graphics::IBaseObject*)((Slot4Fn)*slot)(m, (void*)&a1, (void*)&a2, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a3, a4, a5,
                            (const void*)&g_emptyString, (const void*)&g_emptyString, 0);
        }
    }
    GraphicsStructures::GraphicsStructuresManager* m = GraphicsStructures::GraphicsStructuresManager::Get();
    return (Graphics::IBaseObject*)m->slot2((int)&a1, (int)&a2, a3, a4, a5, (const void*)&g_emptyString, (const void*)&g_emptyString);
}

// From src/Rendering/0x00528090_Eclipse_IGraphicsInternal_DrawMixGui.cpp
// FUNCTION: 0x00528090
void Eclipse::IGraphicsInternal::DrawMixGui(const void* arg)
{
    void** vt = *(void***)renderThreadDriver;
    void* h = ((Stub::Holder*)arg)->GetDword_0x0(0);
    void* v = ((SmartData::Attribute*)h)->Get();
    ((VFnA)vt[0x11c / 4])(renderThreadDriver, v);

    void** vt2 = *(void***)objD;
    void* vs = Renderer::GetViewState(1);
    ((VFnB)vt2[8 / 4])(objD, objE, vs);

    vt = *(void***)renderThreadDriver;
    ((VFnB)vt[0x11c / 4])(renderThreadDriver, 0, 0);
}

// From src/Rendering/0x00529530_Eclipse_IGraphicsInternal_BuildMixGuiQuad.cpp
// FUNCTION: 0x00529530
void Eclipse::IGraphicsInternal::BuildMixGuiQuad()
{
    if (objE != 0)
        submitDriver->vf6C(objE);

    GraphicsStructures::VertexElement* elems = new GraphicsStructures::VertexElement[3];
    int* decl = (int*)elems;
    decl[12] = -1;
    decl[2] = 3;
    decl[3] = 0;
    decl[5] = 0;
    decl[1] = 0;
    decl[0] = 0;
    decl[4] = 0;
    decl[8] = 1;
    decl[9] = 5;
    decl[11] = 0;
    decl[7] = 0x10;
    decl[6] = 0;
    decl[10] = 0;

    unsigned w = vf40();
    float hx = (float)(0.5 / (float)w);
    unsigned h = GetFrequency();
    float hy = (float)(0.5 / (float)h);

    struct Vertex {
        float x, y, z, w;
        float u, v;
    };
    Vertex vertices[4];
    for (int i = 0; i < 4; ++i) {
        vertices[i].z = 0.0f;
        vertices[i].w = 1.0f;
    }
    vertices[0].x = -1.0f; vertices[0].y = -1.0f; vertices[0].u = 0.0f + hx; vertices[0].v = 1.0f + hy;
    vertices[1].x =  1.0f; vertices[1].y = -1.0f; vertices[1].u = 1.0f + hx; vertices[1].v = 1.0f + hy;
    vertices[2].x = -1.0f; vertices[2].y =  1.0f; vertices[2].u = 0.0f + hx; vertices[2].v = 0.0f + hy;
    vertices[3].x =  1.0f; vertices[3].y =  1.0f; vertices[3].u = 1.0f + hx; vertices[3].v = 0.0f + hy;
    void* buffer = directDriver->vf54(vertices, 0x60, 2, 1, 0, 0);

    QuadEntry entry;
    entry.zero1 = 0;
    entry.zero2 = 0;
    entry.stride = GraphicsStructures::GetVertexStride(elems);
    entry.buffer = buffer;

    ECBase::ECDynArray<QuadEntry> v(0);
    v.push_back(entry);
    objE = directDriver->vf64(&v, 4, 1, 0, (int)elems, 0);
}
