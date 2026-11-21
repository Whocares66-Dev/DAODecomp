#include <windows.h>
#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {

unsigned int __cdecl GetVertexStride(void* elements);
}

void* __cdecl operator_new(unsigned int size);
void* __cdecl operator new[](unsigned int);

namespace std {
template<class T> struct vector {
    int alloc;
    T* first; T* last; T* end;
    vector(unsigned int count);
    void push_back(const T& value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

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

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void EnableGameRendering();
    virtual void StartRenderer();
    virtual void ChangeDisplayMode();
    virtual void StopRenderer();
    virtual void DestroyRegisteredObjects();
    virtual void ApplyLightQuality();
    virtual void AddFrameBufferEffect(void* effect);
    virtual void RemoveFrameBufferEffect(void* effect);
    virtual void SetCurrentScene(void* scene);
    virtual void* GetCurrentScene();
    virtual void SetPlayerPosition();
    virtual void* CreateSceneCamera(void* name);
    virtual void vf30();
    virtual void* CreateScene();
    virtual void DestroyScene(void* scene);
    virtual int GetFrequency();
    virtual int vf40();
    char pad0[0xb4 - 4];
    Graphics::GraphicsDriver* directDriver;
    char padB8[8];
    Graphics::GraphicsDriver* submitDriver;
    char pad1[0x108 - 0xc4];
    void* objE;

    void BuildMixGuiQuad();
};
}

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

    std::vector<QuadEntry> v(0);
    v.push_back(entry);
    objE = directDriver->vf64(&v, 4, 1, 0, (int)elems, 0);
}


