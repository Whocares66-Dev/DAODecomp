#include "Graphics/MaterialObjectManager.h"

// The VC8 SDK and compiler intrinsic headers disagree on these signatures.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "GraphicsStructures/SelectionBox.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

namespace Graphics
{
void *GetSubmitDriver();
}

class SubmitDriver
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void ReleaseBatch(void *batch);
};

class D3DDevice
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void *CreateVB(void *vb, unsigned offset, unsigned size, unsigned flags, unsigned d, unsigned e);
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void *CreateBatch(void *vec, unsigned a, unsigned b, unsigned c, void *ptr, unsigned e);
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
    virtual void vfunc64();
    virtual void vfunc65();
    virtual void vfunc66();
    virtual void vfunc67();
    virtual void vfunc68();
    virtual void vfunc69();
    virtual void vfunc70();
    virtual void vfunc71();
    virtual void vfunc72();
    virtual void vfunc73();
    virtual void vfunc74();
    virtual void vfunc75();
    virtual void vfunc76();
    virtual void vfunc77();
    virtual void vfunc78();
    virtual void vfunc79();
    virtual void vfunc80();
    virtual void vfunc81();
    virtual void vfunc82();
    virtual void vfunc83();
    virtual void vfunc84();
    virtual void vfunc85();
    virtual void *LockVB(void *vb, unsigned offset, unsigned size, unsigned flags);
    virtual void UnlockVB(void *vb);
};

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    static D3DGraphicsDriverManager *Get();
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual D3DDevice *GetDevice();
};
} // namespace D3DDriver

class MaterialInstance
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void Draw(void *batch, void *viewState);
};

namespace Renderer
{
void *__stdcall GetViewState(int);
}

namespace GraphicsStructures
{
struct VertexBlock
{
    int d[25];
};
} // namespace GraphicsStructures

class GraphicsDevice
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual int GetHeight();
    virtual int GetWidth();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void RegisterOperation(void *op);
    virtual void ReleaseObject(void *obj);
};

extern GraphicsDevice *g_graphics;

#include <vector>

namespace GraphicsStructures
{
unsigned int GetVertexStride(void *elements);
}

namespace GraphicsStructures
{
struct VertexElemEntry
{
    void *vb;
    int z1;
    int z2;
    unsigned int stride;
};
} // namespace GraphicsStructures

template <> std::vector<GraphicsStructures::VertexElemEntry>::vector(size_type);
template <>
void std::vector<GraphicsStructures::VertexElemEntry>::push_back(const GraphicsStructures::VertexElemEntry &);
template <> __declspec(nothrow) void std::vector<GraphicsStructures::VertexElemEntry>::_Tidy();

// Integer backing storage retains the original function's non-GS stack frame.
struct LiteralWString
{
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    __forceinline LiteralWString(const wchar_t *s)
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::ECString(s);
    }
    __forceinline ~LiteralWString()
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::~ECString();
    }
};

// From
// src/Rendering/0x00554D80_GraphicsStructures_SelectionBox_ReleaseGraphics.cpp
// FUNCTION: 0x00554D80
void GraphicsStructures::SelectionBox::ReleaseGraphics()
{
    SubmitDriver *driver = (SubmitDriver *)Graphics::GetSubmitDriver();
    driver->ReleaseBatch(this->drawBatch);
    this->drawBatch = 0;
}

// From src/Rendering/0x00554DA0_GraphicsStructures_SelectionBox_Execute.cpp
// FUNCTION: 0x00554DA0
void GraphicsStructures::SelectionBox::Execute()
{
    if (!this->visible)
    {
        return;
    }
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    D3DDevice *dev = mgr->GetDevice();
    void *locked = dev->LockVB(this->vertexBuffer, 0, 0, 1);
    *(VertexBlock *)locked = *(VertexBlock *)this->vertices;
    dev->UnlockVB(this->vertexBuffer);
    void **vt = *(void ***)this->materialInstance;
    void *view = Renderer::GetViewState(1);
    ((void(__thiscall *)(void *, void *, void *))vt[2])(this->materialInstance, this->drawBatch, view);
}

// From
// src/Rendering/0x00554E10_GraphicsStructures_SelectionBox_SelectionBox.cpp
// FUNCTION: 0x00554E10
GraphicsStructures::SelectionBox::~SelectionBox()
{
    g_graphics->ReleaseObject(this);
    this->ReleaseGraphics();
}

// From src/Rendering/0x00554E80_GraphicsStructures_SelectionBox_SetCorners.cpp
// FUNCTION: 0x00554E80
void GraphicsStructures::SelectionBox::SetCorners(int *topLeft, int *bottomRight)
{
    int x0 = *topLeft;
    double a0 = (double)x0 + (double)x0;
    float fVar1 = (float)(a0 / (float)(unsigned)g_graphics->GetWidth() - 1.0);
    GraphicsDevice *dev0 = g_graphics;
    int y0 = *(topLeft + 1);
    float fVar2 = (float)-(((double)y0 + (double)y0) / (float)(unsigned)dev0->GetHeight() - 1.0);
    int x1 = bottomRight[0];
    double a2 = (double)x1 + (double)x1;
    float fVar3 = (float)(a2 / (float)(unsigned)g_graphics->GetWidth() - 1.0);
    GraphicsDevice *dev1 = g_graphics;
    int y1 = bottomRight[1];
    double a3 = (double)y1 + (double)y1;
    float fVar4 = (float)-(a3 / (float)(unsigned)dev1->GetHeight() - 1.0);

    SelectionBoxVertex *src = this->vertices;
    SelectionBoxVertex *dst = &this->vertices[4];
    src[0].x = fVar1;
    dst[-4].y = fVar2;
    dst[-3].x = fVar3;
    dst[-2].x = fVar3;
    dst[-3].y = fVar2;
    dst[-2].y = fVar4;
    dst[-1].y = fVar4;
    dst[-1].x = fVar1;
    ((Math::VectorUA4f *)&dst->x)->Math::VectorUA4f::VectorUA4f(this->vertices);
    dst->colorBgra[0] = src->colorBgra[0];
    dst->colorBgra[1] = src->colorBgra[1];
    dst->colorBgra[2] = src->colorBgra[2];
    dst->colorBgra[3] = src->colorBgra[3];
}

// From
// src/Rendering/0x00555000_GraphicsStructures_SelectionBox_CreateGraphics.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x00555000
bool SelectionBox::CreateGraphics()
{
    if (this->drawBatch == 0)
    {
        Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
        {
            LiteralWString name(L"ScreenSpace");
            this->materialInstance = mgr->CreateInstance((ECBase::ECString *)name.storage);
        }
        if (this->materialInstance != 0)
        {
            int *ptr = (int *)new VertexElement[3];
            if (ptr != 0)
            {
                ptr[2] = 3;
                ptr[3] = 0;
                ptr[5] = 0;
                ptr[1] = 0;
                ptr[0] = 0;
                ptr[4] = 0;
                ptr[8] = 4;
                ptr[9] = 10;
                ptr[11] = 0;
                ptr[7] = 0x10;
                ptr[6] = 0;
                ptr[10] = 0;
                ptr[12] = -1;
                D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
                D3DDevice *dev = m->GetDevice();
                if (dev != 0)
                {
                    this->vertexBuffer = dev->CreateVB(this->vertices, 100, 3, 1, 0, 0);
                    if (this->vertexBuffer != 0)
                    {
                        VertexElemEntry e;
                        e.z1 = 0;
                        e.z2 = 0;
                        e.stride = GraphicsStructures::GetVertexStride(ptr);
                        e.vb = this->vertexBuffer;
                        std::vector<VertexElemEntry> vec(0);
                        vec.push_back(e);
                        this->drawBatch = dev->CreateBatch(&vec, 5, 4, 0, ptr, 0);
                        if (this->drawBatch == 0)
                        {
                            return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x005551B0_GraphicsStructures_SelectionBox_SelectionBox.cpp
// FUNCTION: 0x005551B0
GraphicsStructures::SelectionBox::SelectionBox(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    this->drawBatch = 0;
    this->vertexBuffer = 0;
    this->visible = false;
    this->pending = true;
    g_graphics->RegisterOperation(this);
    unsigned char *p = (unsigned char *)&this->vertices[0] + 0x10;
    int i = 5;
    do
    {
        // constructed in place without a null test (the exe has none)
        ((Math::VectorUA4f *)(p - 0x10))
            ->Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0.0f, 0.0f, 1.0f, 1.0f));
        p[0] = b;
        p[1] = g;
        p[2] = r;
        p[3] = a;
        p += 0x14;
        i = i - 1;
    } while (i != 0);
    this->CreateGraphics();
}
