#include <windows.h>

#include <d3d9.h>

namespace D3DDriver {
class D3DDeviceStateCache {
public:
    void DrawPrimitiveUP(unsigned int primitiveType, unsigned int primitiveCount, void* vertexData, unsigned int stride);
};

class D3DGraphicsDriver {
public:
#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
    V10(a) V10(b) V10(c)
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual void SetRenderState(unsigned int state, unsigned int value);
    char pad0[0x1ac - 4];
    D3DDeviceStateCache stateCache;
};
}

extern int DAT_00c140fc;

namespace std {
template<class T> class vector {
public:
    void* proxy;
    T* volatile first;
    T* volatile last;
    T* end;
    __forceinline unsigned int size() { T* p = first; return p ? (last - p) : 0; }
    __forceinline T& operator[](unsigned int i) { return i < size() ? first[i] : *(T*)&DAT_00c140fc; }
    bool empty();
    void clear(bool freeStorage);
};
}

namespace D3DDriver {
struct Vec3 {
    int x, y, z;
};

struct DebugLine {
    Vec3 from;
    int pad0;
    Vec3 to;
    int pad1;
    Vec3 color;
    int pad2;
};

struct LinePair {
    Vec3 a;
    Vec3 b;
};

struct D3DMatrix {
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};

class D3DUmbraRenderer {
public:
    void FlushLines();

    char pad0[4];
    IDirect3DDevice9* device;
    void* vertexDeclaration;
    char pad1[0x3c - 0xc];
    std::vector<DebugLine> debugLines;
    D3DGraphicsDriver* driver;
    unsigned int savedRenderStates[8];
};
}

extern int DAT_00c140fc;

// FUNCTION: 0x008784E0
void D3DDriver::D3DUmbraRenderer::FlushLines()
{
    if (!debugLines.empty()) {
        driver->SetRenderState(0, 1);
        driver->SetRenderState(0x20, 0xf);
        driver->SetRenderState(1, 5);
        driver->SetRenderState(0xb, 0);
        driver->SetRenderState(3, 1);
        driver->SetRenderState(4, 0);
        device->SetVertexShader(0);
        device->SetPixelShader(0);
        D3DMatrix m;
        m._43 = 0.0f; m._42 = 0.0f; m._41 = 0.0f; m._34 = 0.0f;
        m._32 = 0.0f; m._31 = 0.0f; m._24 = 0.0f; m._23 = 0.0f;
        m._21 = 0.0f; m._14 = 0.0f; m._13 = 0.0f; m._12 = 0.0f;
        m._44 = 1.0f; m._33 = 1.0f; m._22 = 1.0f; m._11 = 1.0f;
        device->SetTransform(D3DTS_WORLD, (D3DMATRIX*)&m);
        device->SetFVF(2);
        for (unsigned int i = 0; i < debugLines.size(); ++i) {
            DebugLine* line = &debugLines[i];
            LinePair v;
            v.a = line->from;
            v.b = line->to;
            D3DMATERIAL9 material;
            material.Diffuse.r = 0.0f; material.Diffuse.g = 0.0f; material.Diffuse.b = 0.0f; material.Diffuse.a = 0.0f;
            material.Ambient.r = 0.0f; material.Ambient.g = 0.0f; material.Ambient.b = 0.0f; material.Ambient.a = 0.0f;
            material.Specular.r = 0.0f; material.Specular.g = 0.0f; material.Specular.b = 0.0f; material.Specular.a = 0.0f;
            material.Emissive.r = *(float*)&line->color.x;
            material.Emissive.g = *(float*)&line->color.y;
            material.Emissive.b = *(float*)&line->color.z;
            material.Emissive.a = 1.0f;
            material.Power = 0.0f;
            device->SetMaterial(&material);
            driver->stateCache.DrawPrimitiveUP(2, 1, &v, 0xc);
        }
        debugLines.clear(false);
    }
}
