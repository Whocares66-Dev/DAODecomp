#include "Graphics/MaterialObjectInstance.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
#include "Graphics/TemplateShaderParam.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointer.h"
#include <vector>
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace Math { class VectorUA4f; }

template<class T> Graphics::MaterialObjectInstance::IParameterValueProvider<T>::~IParameterValueProvider()
{
}

namespace Math { struct VectorUA4f; }
namespace ECBase { template<class T> struct ECDynArray; }
namespace Core {
template <class K, class V>
struct Map {
    void Find(void* result, K* key);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Graphics {


struct Iterator {
    int* volatile arr;
    char* volatile index;
    __forceinline ECBase::ECDynArray<Math::VectorUA4f>* operator*() const {
        char* n; int* a = arr;
        if (a) { n = index; } else { _invalid_parameter_noinfo(); n = index; }
        if (n == (char*)a[1]) _invalid_parameter_noinfo();
        return (ECBase::ECDynArray<Math::VectorUA4f>*)(n + 0x10);
    }
};
struct FindResult {
    Iterator it;
    bool found;
};

struct MaterialObject {
    char pad0[0x90];
    Core::Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
    ECBase::ECDynArray<Math::VectorUA4f>* FindVector4ArrayParameter(void* param_1);
};
}

__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

template<class T> unsigned int Graphics::TemplateShaderParam<T>::GetValueSize()
{
    return sizeof(T);
}

template<class T> bool Graphics::TemplateShaderParam<T>::Apply(void* vs, void* ps, void* unknown, void* driver)
{
    return true;
}

class GFxMovieView;

template <class T>
class GPtr {
public:
    GPtr() : pObject(0) {}
    ~GPtr() {
        if (pObject) {
            void** vt = *(void***)((char*)pObject + 8);
            ((void (__fastcall*)(void*, int))vt[1])(pObject, 0);
        }
    }
    T* pObject;
};

namespace Multithreading {
}

class GuiMovieEntry {
public:
    GPtr<GFxMovieView> first;
    int unk4;
    Multithreading::SynchSafePointer<int> safePtr;
    ~GuiMovieEntry();
};

namespace GraphicsStructures {
template <class T>
class Array {
public:
    Array(unsigned int capacity);
    void SetCapacity(unsigned int capacity);
private:
    int unk0, unk4, unk8;
};

template <>
class Array<Math::Vector4f> {
public:
    Array(unsigned int capacity);
    void SetCapacity(unsigned int capacity);
private:
    int unk0, unk4, unk8;
};
}

namespace GraphicsStructures {

class MeshParticle;

template <class T>
class ObjectNodeEmitterMesh {
public:
    ObjectNodeEmitterMesh(void* owner, void* blueprint);
    static void* operator new(unsigned int, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class ObjectNodeEmitterBlueprint {
public:
    static void* ConstructMeshNode(void* memory, void* owner, void* blueprint);
};

}

namespace D3DDriver {

class D3DDevice {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual int CreateDrawBuffer(void* indexBuffer, void* batch, int a, int b, int c, int d, int e,
                                 void* vertexDecl, int f, int g, int h);
    int CreateBatch(void* indexBuffer, void* batch, void* vertexDecl)
    {
        return CreateDrawBuffer(indexBuffer, batch, 0x600, 0, 0, 0, 0, vertexDecl, 0x400, 0, 1);
    }
};

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual D3DDevice* GetDevice();
};

}

namespace GraphicsStructures {

class ObjectNodeEmitterSprite : public ObjectNode {
public:
    virtual ~ObjectNodeEmitterSprite();
    int GetVertexStride();
};

class SpriteParticle;

class IfaceAt180 {
public:
    virtual void Notify180();
};

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite, public IfaceAt180 {
public:
    bool CreateDrawBatch(void* declaration);
};

}

struct VertexPool { int pad[0x24 / 4]; void* vb24; void* vb28; };
extern VertexPool* g_particleStandardVertexPool;

template<> std::vector<Math::Float4>::vector(size_type);
template<> void std::vector<Math::Float4>::push_back(const Math::Float4&);
template<> __declspec(nothrow) void std::vector<Math::Float4>::_Tidy();

namespace Multithreading {
template <class T>
class SynchSafePointerT {
public:
    SynchSafePointerT(void* object);
};
}

namespace Resources {
class Resources {
public:
    void* Data();
};
}

namespace TexManager {
class TextureManager {
public:
    static void* GetResourceTexture(void* out, void* resource);
};
}

namespace Multithreading {

}

namespace Core {
template <class T> class VectorBase {
public:
    int pad[4];
    template <class U> void VectorRemoveValue(U& value);
};
}

namespace D3DDriver {
class D3DResetable;
class D3DGraphicsDriver {
public:
    int pad0[0x174 / 4];
    Core::VectorBase<D3DResetable*> resetables;
    Multithreading::Mutex resetablesMutex;
    void UnregisterResetable(D3DResetable* resetable);
};
}

// From src/Rendering/0x004F25D0_Graphics_MaterialObjectInstance_IParameterValueProvider_IParameterValueProvider.cpp
// FUNCTION: 0x004F25D0 Graphics::MaterialObjectInstance::IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> >::~IParameterValueProvider();

// From src/Rendering/0x004FF730_Graphics_MaterialObject_FindVector4ArrayParameter.cpp
// FUNCTION: 0x004FF730
ECBase::ECDynArray<Math::VectorUA4f>* Graphics::MaterialObject::FindVector4ArrayParameter(void* param_1)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    param_1 = (void*)names->FindId(param_1);
    FindResult r;
    vector4ArrayDefaults.Find(&r, (unsigned int*)&param_1);
    if (r.found) {
        return *r.it;
    }
    return 0;
}

// From src/Rendering/0x0050FAF0_Graphics_TemplateShaderParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050FAF0
template <>
void Graphics::TemplateShaderParam<float>::GetMemoryFootprint(int* own, int* children)
{
    int* pOwn = own;
    int* pChildren = children;
    *own = 0;
    *children = 0;
    ((Graphics::MaterialParam*)this)->Graphics::MaterialParam::GetMemoryFootprint((int*)&own, (int*)&children);
    *pOwn += (unsigned int)own + 0x30;
    *pChildren += (unsigned int)children;
}

// From src/Rendering/0x0050FCA0_Graphics_TemplateShaderParam_GetValueSize.cpp
// FUNCTION: 0x0050FCA0 Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize
template unsigned int Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize();

// From src/Rendering/0x0050FD90_Graphics_TemplateShaderParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050FD90
template <>
void Graphics::TemplateShaderParam<Math::Vector4f>::GetMemoryFootprint(int* own, int* children)
{
    int* pOwn = own;
    int* pChildren = children;
    *own = 0;
    *children = 0;
    ((Graphics::MaterialParam*)this)->Graphics::MaterialParam::GetMemoryFootprint((int*)&own, (int*)&children);
    *pOwn += (unsigned int)own + 0x50;
    *pChildren += (unsigned int)children;
}

// From src/Rendering/0x00510020_Graphics_TemplateShaderParam_Apply.cpp
// FUNCTION: 0x00510020 Graphics::TemplateShaderParam<float>::Apply
template bool Graphics::TemplateShaderParam<float>::Apply(void* vs, void* ps, void* unknown, void* driver);

// From src/Rendering/0x00528F30_GuiMovieEntry_GuiMovieEntry.cpp
// FUNCTION: 0x00528F30
GuiMovieEntry::~GuiMovieEntry()
{
}

// From src/Rendering/0x0053F3D0_GraphicsStructures_Array_Array.cpp
// FUNCTION: 0x0053F3D0
GraphicsStructures::Array<Math::Vector4f>::Array(unsigned int capacity)
{
    unk4 = 0;
    unk8 = 0;
    unk0 = 0;
    if (capacity != 0) {
        SetCapacity(capacity);
    }
}

// From src/Rendering/0x00560080_GraphicsStructures_ObjectNodeEmitterBlueprint_ConstructMeshNode.cpp
// FUNCTION: 0x00560080
void* GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructMeshNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeEmitterMesh<MeshParticle>(owner, blueprint);
}

// From src/Rendering/0x005861A0_GraphicsStructures_ObjectNodeEmitterSpriteLinked_CreateDrawBatch.cpp
// FUNCTION: 0x005861A0
template<class T>
bool GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::CreateDrawBatch(void* declaration)
{
    ReleaseDrawBatch();
    int stride = GetVertexStride();
    float elem[4];
    *(void**)&elem[0] = g_particleStandardVertexPool->vb24;
    *(int*)&elem[1] = 0;
    *(int*)&elem[2] = 0;
    *(int*)&elem[3] = stride;
    std::vector<Math::Float4> batch(0);
    batch.push_back(*reinterpret_cast<const Math::Float4*>(elem));
    D3DDriver::D3DDevice* device = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
    drawBatch = (Graphics::Batch*)device->CreateBatch(g_particleStandardVertexPool->vb28, &batch, declaration);
    return true;
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>;

// From src/Rendering/0x00845BE0_TexManager_TextureManager_GetResourceTexture.cpp
// FUNCTION: 0x00845BE0
void* TexManager::TextureManager::GetResourceTexture(void* out, void* resource)
{
    volatile int tmp = 0;
    void* d = ((Resources::Resources*)resource)->Data();
    if (d == 0) {
        ((Multithreading::SynchSafePointerT<int>*)out)->Multithreading::SynchSafePointerT<int>::SynchSafePointerT(0);
        return out;
    }
    d = ((Resources::Resources*)resource)->Data();
    ((Multithreading::SynchSafePointer<void>*)out)->Multithreading::SynchSafePointer<void>::SynchSafePointer<void>(d);
    return out;
}

// From src/Rendering/0x0086B330_D3DDriver_D3DGraphicsDriver_UnregisterResetable.cpp
// FUNCTION: 0x0086B330
void D3DDriver::D3DGraphicsDriver::UnregisterResetable(D3DResetable* resetable)
{
    resetablesMutex.Lock(-1);
    resetables.VectorRemoveValue(resetable);
    resetablesMutex.Unlock();
}
