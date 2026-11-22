#pragma once
#include <stdlib.h>
#include <xmmintrin.h>
#define push_back __declspec(noalias) push_back
#define GetVectorRange __declspec(noalias) GetVectorRange

#include <windows.h>
#include "Multithreading/ScopedLock.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    vector(unsigned int n);
    void push_back(const T& value);
    void _Tidy() throw();
    ~vector();
    void VectorReserveIfLarger(unsigned int n);
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned i) { return i < size() ? first[i] : s_default; }
};
template<class K, class V> class _Tree { public: void _Erase(void* node); };
class wstring {
public:
    int p0;
    wchar_t* ptr;
    int p8[3];
    unsigned size;
    unsigned capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}
namespace ECBase {
class ECString { public: int pad[6]; bool EqualsNoCase(ECString* other); };
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline ECDynArray(unsigned n) : std::vector<T>(n) {}
    __forceinline T& At(unsigned i) { if (i < this->size()) return (*this)[i]; return std::vector<T>::s_default; }
    void Clear(bool freeMemory);
};
}
template<class T> class FixedArray {
public:
    T* data;
    unsigned count;
    void Resize(unsigned n);
    static T s_default[5];
};
class Core { public:
    void GetVectorRange(void* outBegin, void* outEnd);
    void VectorRemoveValue(void** value);
    void VectorReserveIfLarger(unsigned n);
};
namespace Graphics {
class RenderTarget {
public:
    virtual void vf00();
    virtual int vf04();
    virtual int vf08();
    int unk4;
    float f8, fC;
    int unk10;
    unsigned flags14;
};
class MaterialSemantic { public: int GetTechnique(); };
class MaterialObjectInstance {
public:
    virtual void vf00(); virtual void vf04();
    virtual void vf08(void* surface, void* context, int flag);
    void SetSemanticOverride(void* material, int clearAfterRender);
};
class Driver {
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
    virtual void vf2C(void* a);
    virtual void vf30(float r, float g, float b, float a);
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
    virtual void vf5C(void* p);
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C(void* p);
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
    virtual RenderTarget* vfD0(int a, int b);
    virtual void vfD4();
    virtual void vfD8(void* p);
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0(float* r, float* g, float* b, float* a);
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C(RenderTarget* t, int a, int b, int c);
};
void* __cdecl GetCurrentDriver();
Driver* __cdecl GetSubmitDriver();
}
namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual int vf24();
};
}
class Stub { public: int GetDword_0xC0(); };
class Resources { public: int Size(); void* Data(); };
namespace Gff4 {
struct Field { unsigned unk0; unsigned short type, unk6; unsigned offset; };
class TemplateView { public: Field* FindFieldById(unsigned fieldId); };
class StructReader {
public:
    void* image; unsigned imageSize; unsigned pad8; char* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
};
class ListReader {
public:
    char* dataPtr; void* image; unsigned imageSize; unsigned elemSize;
    void GetStructElement(void* out, unsigned index);
    __forceinline void Set(char* ptr, void* img, unsigned sz, unsigned ty) { dataPtr=ptr; image=img; imageSize=sz; elemSize=ty; }
};
class ImageView { public: void* data; unsigned size; void GetRootStructReader(void* out); };
}
namespace General { class SafePointer { public: void* Assign(void* target); }; }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* p;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
class ResourceHandle : public General::SafePointer {
public:
    Multithreading::SynchSafePointer<int> ptr;
    int unk4;
    ResourceHandle& operator=(const ResourceHandle& p);
};
namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    ResourceHandle Load(void* name, int flags, unsigned char allowAsync);
};
}
namespace SmartData {
class TokenData {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(std::wstring* out, unsigned token);
};
class TokenManager {
public:
    int pad0; TokenData data4;
    void SetObject(unsigned token, void* obj);
    static TokenManager* Get();
};
}
namespace ECMemory { void __cdecl operator_delete(void* p); }
void* operator_new(unsigned size);
unsigned Crc32Wide(void* data, int length);

namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    virtual void Run(void* arg);
    int unk4;
    ECBase::ECString name;
    int pad20[(0x88-0x20)/4];
    unsigned char availability88;
    void Refresh();
    void SetEnabled(bool enabled);
    void BlendFrom(void* other, float t);
};
struct ClearColor { float r,g,b,a; };
class FrameBufferResource {
public:
    int pad0[0x54/4]; Graphics::RenderTarget* target54;
    int pad58[(0x70-0x58)/4]; int unk70;
    ClearColor GetClearColor() const;
};
class ICameraInternal { public: void ApplyViewport(); };
class FBRenderTargetResource {
public:
    virtual void vf00(); virtual bool Create(); virtual void vf08();
    virtual void vf0C(int flags); virtual void vf10(); virtual void SetFormat(int format);
    int pad4[10]; int field2C, field30; int pad34[0x11];
    FBRenderTargetResource(const std::wstring& name);
    void SetTextureParam8(float value); void SetTextureParamC(float value);
};
class FrameBufferEffects {
public:
    std::vector<FrameBufferEffect*> effects;
    unsigned char enabled;
    FrameBufferEffects(unsigned reserve);
    ~FrameBufferEffects();
    static void ForgetBoundTarget(void* target);
    static void DrawFilterQuad(void* filter, void* semantic);
    static void __cdecl OnResize(int width,int height,int targetWidth,int targetHeight,unsigned char force);
    void SendEvent(void* arg);
    FrameBufferEffect* Find(ECBase::ECString* name);
    static void ClearTargets();
    static void TriggerEvent(int event);
    void BlendValuesFrom(void* other,float t);
    static void RemoveAutoClearTarget(void* target);
    void Sort();
    unsigned LoadAndAdd(void* name,bool enabled);
    void Add(void* effect,unsigned char sort);
    void DeleteAll();
    static void LoadFile(Resources* resource,FrameBufferEffects* manager);
    static void Shutdown();
    static void CreatePreallocatedResource();
    static void SetAreaColorCurve(void* name);
    static void ClearAreaColorCurve();
    static void Startup(void* device,void* initialEffects);
    __forceinline unsigned Size() const { return effects.first == 0 ? 0 : effects.last-effects.first; }
    __forceinline FrameBufferEffect** Data() {
        FrameBufferEffect** p=effects.first;
        if (Size()!=0) {
            if (p>effects.last) _invalid_parameter_noinfo();
            if (p>=effects.last) _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }
    static void* s_fullScreenQuad;
    static void* s_fullScreenQuadVertexBuffer;
    static int s_mainWidth,s_mainHeight;
    static float s_viewportScaleX,s_viewportScaleY;
    static unsigned char s_started;
    static Graphics::Driver* s_driver;
    static FBRenderTargetResource** s_preallocatedResources;
};
struct TreeNode { TreeNode* f0; TreeNode* f4; TreeNode* f8; };
extern FixedArray<unsigned int> s_boundTargets;
extern unsigned char g_effectPassFlag;
void __cdecl SetEffectPassFlag(); void __cdecl ClearEffectPassFlag();
void* __cdecl ResolveCamera(void* node);
int __cdecl LoadFrameBufferEffects(void* fileName,void* effectsOut);
FrameBufferEffect* LoadFBEffectFromGFF(void* gffStruct);
extern std::vector<unsigned int>* s_pendingFBEffectRequests;
extern std::_Tree<int,int> s_sharedTargets;
extern ResourceHandle g_areaColorCurveTexture,g_defaultColorCurveTexture;
void __cdecl LoadFBEffectFileByName(void* fileName);
void __cdecl CreateFullScreenQuad();
}
namespace std { void _Sort(Renderer::FrameBufferEffect** first,Renderer::FrameBufferEffect** last,int ideal,int pred); }
extern Multithreading::Mutex g_renderTargetMutex;
extern Core g_autoClearResources;
extern Graphics::RenderTarget* g_mainRenderTarget;
extern Eclipse::IGraphicsInternal* g_graphics;
extern unsigned char g_frameEffectsEnabled;
extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects,g_screenFrameBufferEffects;
extern Renderer::FrameBufferEffects* g_currentFrameBufferEffects;
extern Renderer::TreeNode* DAT_00C1EA84;
extern int DAT_00C1EA88;

#undef GetVectorRange
#undef push_back
#include <Renderer/IUmbraRenderer.h>
struct __declspec(align(16)) Vector3 { float x,y,z,w; Vector3(); };
struct __declspec(align(16)) Vector4 { float x,y,z,w; };
struct Matrix4x4 { float m[16]; };
namespace Graphics {
struct ExternalDeviceCaps { int pad0[5]; bool unk14; };
class ICamera { public:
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
virtual void GetForward(Vector3*);
virtual void GetUp(Vector3*);
virtual void vf34();
virtual void GetPosition(Vector3*);
};
class IBaseObject { public:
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
virtual void SetFlags(unsigned);
virtual void vfA0();
virtual unsigned GetFlags();
};
class IRenderable { public: virtual void vf00(); virtual Core* GetNodes(); };
class IAnimatable { public: virtual void vf00(); };
}
namespace GraphicsStructures { class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {}; }
namespace Graphics {
class IRenderableNode { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual int GetKind();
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
virtual Graphics::IRenderable* GetOwnerRenderable();
int pad4[8]; unsigned flags;
};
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
virtual void Clear(unsigned);
virtual void SetClearColor(float,float,float,float);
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
virtual void SetRenderState(unsigned,unsigned);
virtual void vfA0();
virtual void vfA4();
virtual ExternalDeviceCaps* GetMesh();
virtual void vfAC();
virtual void vfB0();
virtual void vfB4();
virtual void vfB8();
virtual void vfBC();
virtual void vfC0();
virtual void vfC4();
virtual void vfC8();
virtual void CopyBackBufferToSurface(RenderTarget*,int);
};
}
namespace Renderer { class Renderer { public: void SetClearFlags(unsigned*); void Clear(); }; }
namespace Eclipse { class IGraphics { public:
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
virtual Renderer::Renderer* GetRenderer();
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
virtual bool IsGameRenderingEnabled();
}; }
struct UserPointer { Graphics::IRenderableNode* node; Graphics::IBaseObject* object; };
namespace Umbra { class Commander { public:
 class OcclusionQuery { public: int getIndex(); bool getWaitForResult(); void setResult(bool,int); };
 class Instance { public: UserPointer* getUserPointer(); };
 class Viewer { public: void getProjectionMatrix(Matrix4x4*,int); void getCellToCameraMatrix(Matrix4x4*); };
 Commander(); virtual ~Commander(); int unk4;
 OcclusionQuery* getOcclusionQuery(); Instance* getInstance(); Viewer* getViewer(); const char* getTextMessage(); void getLine3D(Vector3*,Vector3*,Vector4*);
}; }
namespace Renderer {
extern bool g_umbraSkippedForMultiGpu;
class EclipseUmbraScene { public: int pad0[10]; Graphics::ICamera* camera; };
class EclipseUmbraCommander : public Umbra::Commander { public:
 EclipseUmbraCommander(void* owner); virtual ~EclipseUmbraCommander(); virtual void command(unsigned int); void FlushQueries();
 EclipseUmbraScene* owner; unsigned char flag;
 std::vector<unsigned> v1; ECBase::ECDynArray<unsigned> v2; std::vector<unsigned> v3;
};
void* __cdecl GetPreallocatedResource(int);
unsigned __cdecl GetMinOfLimits();
}
extern Renderer::IUmbraRenderer* g_pUmbraRenderer;
extern bool g_depthPassColorWrite,g_rendererSceneEnabled,g_inUmbraDepthPass,g_umbraDrawDisabled;

