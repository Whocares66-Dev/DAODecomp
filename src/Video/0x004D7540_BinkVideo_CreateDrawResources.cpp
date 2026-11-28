#include "Math/Vector4f.h"
#include "GraphicsStructures/VertexElement.h"
#include <stddef.h>
#include "Graphics/IMemoryFootprint.h"
// This unit still builds on its own fake std (string, vector) and the old
// MaterialShader view, moved here from Graphics/MaterialShader.h when that
// header became the real class (cluster SP3); it needs a rewrite on the real
// headers (dev/2026-11-24-cluster-SP.md).
namespace std
{
struct wstring
{
    int pad[5];
    wstring(const wstring &other);
    ~wstring();
};
} // namespace std
namespace Graphics
{
class MaterialShader : public Graphics::IMemoryFootprint
{
  public:
    std::wstring name;
    int pad18[2];
    int field20;
    int pad24;
    unsigned char flag28;
    int serial2c;
    static int s_nextSerial;
    MaterialShader(std::wstring *n, int kind);
    virtual void Bind() = 0;
    virtual void IsValid() = 0;
    virtual void GetTechnique();
    virtual ~MaterialShader();
};
} // namespace Graphics
inline void *operator new(size_t, void *p)
{
    return p;
}
// The verified header omits these two out-of-line entry points.
struct FUN_004C2480 : std::wstring
{
    FUN_004C2480(const wchar_t *);
};
#pragma comment(linker, "/alternatename:??0FUN_004C2480@@QAE@PB_W@Z=??0wstring@std@@QAE@PB_W@Z")

struct ShaderHandleEntry : Graphics::MaterialShader
{
    void *GetDword_0x34();
};
#pragma comment(                                                                                                       \
    linker,                                                                                                            \
    "/alternatename:?GetDword_0x34@ShaderHandleEntry@@QAEPAXXZ=?GetDword_0x34@MaterialShader@Graphics@@QAEPAXXZ")
namespace D3DDriver
{
struct D3DStateChange
{
    int a, b, c, d;
};
} // namespace D3DDriver
namespace std
{
template <class T> struct vector
{
    void *proxy;
    T *first;
    T *last;
    T *end;
    vector(unsigned);
    void resize(unsigned);
    void _Tidy();
};

struct string
{
    int proxy;
    union {
        int buf[4];
        char *ptr;
    };
    unsigned size, capacity;
    string &assign(const char *, unsigned);
};
} // namespace std
namespace Multithreading
{
template <class T> struct SynchSafePointer
{
    T *ptr;
    void *counter;
    SynchSafePointer &operator=(const SynchSafePointer &);
    void Release();
    T *GetDword_0x0();
};
} // namespace Multithreading
namespace Graphics
{
class MaterialShaderManager
{
  public:
    static MaterialShaderManager *Get();
    Multithreading::SynchSafePointer<MaterialShader> *GetPixelShader(Multithreading::SynchSafePointer<MaterialShader> *,
                                                                     const std::wstring &);
    Multithreading::SynchSafePointer<MaterialShader> *GetVertexShader(
        Multithreading::SynchSafePointer<MaterialShader> *, const std::wstring &);
};
class GraphicsDriver
{
  public:
    virtual ~GraphicsDriver();
    virtual void ToggleFullscreen();
    virtual void SetDisplayMode();
    virtual void CreateSwapChain();
    virtual void CreateDefaultSwapChain();
    virtual void DestroySwapChain();
    virtual void GetDisplaySettings();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void Present();
    virtual void Clear();
    virtual void SetClearColor();
    virtual void SetClearDepth();
    virtual void SetClearStencil();
    virtual void CreateViewport();
    virtual void DestroyViewport();
    virtual void SetScissorRect();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void IsInScene();
    virtual void CreateVertexStream();
    virtual void CreateIndexStream();
    virtual void DestroyStream();
    virtual void CreateIndexedBatch();
    virtual int CreateBatch(std::vector<Math::Vector4f> *, int, int, int, GraphicsStructures::VertexElement *, int);
};
} // namespace Graphics
extern float g_binkTargetWidth, g_binkTargetHeight;
extern int g_binkQuadVertexBuffer, g_binkVertexDeclaration;
extern Multithreading::SynchSafePointer<Graphics::MaterialShader> g_binkNoAlphaPixelShader, g_binkAlphaPixelShader,
    g_binkVertexShader;
namespace Renderer
{
struct VertexStream;
}
namespace ECBase
{
template <class T> struct ECDynArray
{
    static int s_default[4];
};
} // namespace ECBase
extern "C" void _invalid_parameter_noinfo();
void __cdecl operator delete(void *) throw();
namespace BinkVideo
{
void CreateDrawResources(Graphics::GraphicsDriver *, unsigned, unsigned);
extern int s_noAlphaPsYplane, s_noAlphaPsCrplane, s_noAlphaPsCbplane, s_noAlphaPsAlpha, s_alphaPsYplane,
    s_alphaPsCrplane, s_alphaPsCbplane, s_alphaPsAplane, s_alphaPsAlpha;
} // namespace BinkVideo
typedef int(__thiscall *CreateStream)(void *, int, int, int, int, int, int);
typedef int(__thiscall *CreateBatch)(void *, void *, int, int, int, void *, int);
typedef int(__thiscall *GetParam)(void *, void *, std::string *);
__forceinline int *element(std::vector<Math::Vector4f> &v)
{
    if (v.first && (v.last - v.first))
    {
        if ((unsigned)(v.last - v.first) <= 0)
            _invalid_parameter_noinfo();
        return (int *)v.first;
    }
    return ECBase::ECDynArray<Renderer::VertexStream>::s_default;
}
__forceinline void param(int &out, Graphics::GraphicsDriver *device, void *shader, const char *name, unsigned len,
                         int slot)
{
    std::string s;
    s.capacity = 15;
    s.size = 0;
    *(char *)s.buf = 0;
    s.assign(name, len);
    out = ((GetParam)(*(void ***)device)[slot / 4])(device, shader, &s);
    if (s.capacity >= 16)
        operator delete(s.ptr);
}
__forceinline void vertexParam(int &out, Graphics::GraphicsDriver *device,
                               Multithreading::SynchSafePointer<Graphics::MaterialShader> &shader, const char *name,
                               unsigned len, int slot)
{
    std::string s;
    s.capacity = 15;
    s.size = 0;
    *(char *)s.buf = 0;
    s.assign(name, len);
    out = ((GetParam)(*(void ***)device)[slot / 4])(
        device, static_cast<ShaderHandleEntry *>(shader.GetDword_0x0())->GetDword_0x34(), &s);
    if (s.capacity >= 16)
        operator delete(s.ptr);
}
// FUNCTION: 0x004D7540
void BinkVideo::CreateDrawResources(Graphics::GraphicsDriver *device, unsigned width, unsigned height)
{
    g_binkTargetWidth = (float)width;
    g_binkTargetHeight = (float)height;
    g_binkQuadVertexBuffer = ((CreateStream)(*(void ***)device)[0x54 / 4])(device, 0, 96, 3, 1, 0, 0);
    std::vector<Math::Vector4f> v(0);
    ((std::vector<D3DDriver::D3DStateChange> &)v).resize(1);
    element(v)[2] = 0;
    element(v)[1] = 0;
    element(v)[3] = 24;
    element(v)[0] = g_binkQuadVertexBuffer;
    GraphicsStructures::VertexElement elems[3];
    elems[0].type = 3;
    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].usage = 9;
    elems[0].usageIndex = 0;
    elems[1].type = 1;
    elems[1].offset = 16;
    elems[1].stream = 0;
    elems[1].usage = 5;
    elems[1].usageIndex = 0;
    elems[2].stream = -1;
    g_binkVertexDeclaration = device->CreateBatch(&v, 4, 1, 0, elems, 0);
    {
        int storage[7];
        std::wstring &name = *(std::wstring *)storage;
        reinterpret_cast<FUN_004C2480 *>(&name)->FUN_004C2480::FUN_004C2480(L"binkNoAlpha.psh");
        Multithreading::SynchSafePointer<Graphics::MaterialShader> tmp;
        g_binkNoAlphaPixelShader = *Graphics::MaterialShaderManager::Get()->GetPixelShader(&tmp, name);
        tmp.Release();
        name.~wstring();
    }
    {
        int storage[7];
        std::wstring &name = *(std::wstring *)storage;
        reinterpret_cast<FUN_004C2480 *>(&name)->FUN_004C2480::FUN_004C2480(L"binkAlpha.psh");
        Multithreading::SynchSafePointer<Graphics::MaterialShader> tmp;
        g_binkAlphaPixelShader = *Graphics::MaterialShaderManager::Get()->GetPixelShader(&tmp, name);
        tmp.Release();
        name.~wstring();
    }
    {
        int storage[7];
        std::wstring &name = *(std::wstring *)storage;
        reinterpret_cast<FUN_004C2480 *>(&name)->FUN_004C2480::FUN_004C2480(L"bink.vsh");
        Multithreading::SynchSafePointer<Graphics::MaterialShader> tmp;
        g_binkVertexShader = *Graphics::MaterialShaderManager::Get()->GetVertexShader(&tmp, name);
        tmp.Release();
        name.~wstring();
    }
    void *shader = static_cast<ShaderHandleEntry *>(g_binkNoAlphaPixelShader.GetDword_0x0())->GetDword_0x34();
    param(s_noAlphaPsYplane, device, shader, "YplaneNPA", 9, 0x114);
    param(s_noAlphaPsCrplane, device, shader, "cRplaneNPA", 10, 0x114);
    param(s_noAlphaPsCbplane, device, shader, "cBplaneNPA", 10, 0x114);
    param(s_noAlphaPsAlpha, device, shader, "AlphaNPA", 8, 0x118);
    shader = static_cast<ShaderHandleEntry *>(g_binkAlphaPixelShader.GetDword_0x0())->GetDword_0x34();
    param(s_alphaPsYplane, device, shader, "Yplane", 6, 0x114);
    param(s_alphaPsCrplane, device, shader, "cRplane", 7, 0x114);
    param(s_alphaPsCbplane, device, shader, "cBplane", 7, 0x114);
    param(s_alphaPsAplane, device, shader, "Aplane", 6, 0x114);
    param(s_alphaPsAlpha, device, shader, "Alpha", 5, 0x118);
    static int s_vsAdjustParam;
    vertexParam(s_vsAdjustParam, device, g_binkVertexShader, "AdjustParam", 11, 0x118);
    ((std::vector<void *> &)v)._Tidy();
}
