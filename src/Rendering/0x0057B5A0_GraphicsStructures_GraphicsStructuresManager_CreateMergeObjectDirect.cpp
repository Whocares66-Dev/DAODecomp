#include "ECBase/ECString.h"
#include <vector>
#include "Graphics/IMemoryFootprint.h"
#include "ResourceHandle.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace ECMemory {
void __cdecl PushPoolId(unsigned id);
void __cdecl PopPoolId(unsigned id) throw();
}

namespace GraphicsStructures { class ObjectBlueprint; class Object; }
namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(T* object);
    void Release();
    T* Get();
    ~SynchSafePointer() { Release(); }
};
}

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BP;
namespace std {
template<> class vector<BP, allocator<BP> > {
public:
    int unk0;
    BP* first;
    BP* last;
    BP* end;
    void _Tidy();
    ~vector() { _Tidy(); }
    void push_back(const BP& value);
};
}

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        return i < size() ? std::vector<T>::operator[](i) : s_default;
    }
    __forceinline const T& operator[](unsigned i) const {
        return i < size() ? std::vector<T>::operator[](i) : s_default;
    }
};
template<> struct ECDynArray<BP> : std::vector<BP> {
    static BP s_default;
    ECDynArray(unsigned count = 0);
    void erase_at(unsigned index);
};
}
typedef ECBase::ECDynArray<ECBase::ECString> Names;
namespace GraphicsStructures {
class ObjectBlueprint {
public:
    Object* Instantiate(const std::wstring& name, int w1, int w2, int w3, ECBase::ECDynArray<BP>* parts);
};
}
namespace Graphics {
class IBaseObject;
class IGraphicsStructuresManager : public IMemoryFootprint {
public:
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void * CreateObjectFromArgs(void*name, void*name2, int a, int b, int c, void*name3, void*variant);
    virtual void * CreateObject(void*objectParams);
    virtual void * CreateObjectDirect(void*name, void*objectName, int a3, int pool, int w1, int w2, int w3, void*replaceNode, void*variant, void*lightmaps);
    virtual void * CreateCrustObject(void*name, void*name2, int a3, int a4, int a5, int a6);
    virtual void * CreateCrustObjectDirect(void*name, void*effectName, Graphics::IBaseObject* target, int a4, int pool, int w1, int w2, int w3);
    virtual void * CreatePolygonObject(void*points, unsigned int count, int a, int b);
    virtual void RegisterObject(void*object);
    virtual void UnregisterObject(void*object);
    virtual void * FindByName(void*name);
    virtual void * CreateMergeObject(void*a, void*b, int c, int d, int e);
    virtual Graphics::IBaseObject* CreateMergeObjectDirect(const Names& partNames, const std::wstring& objectName, int a3, int pool, int w1, int w2, int w3);
    virtual void * CreateMergeObjectWithMorph(void*name, int a, int b, int c, int d);
    virtual void ApplyLightmapToExistingModel(void*object, void*block, int a3, int pool);
    virtual void * GetMorph(void*out, void*name);
    virtual unsigned char AddObjectMorphTargets(void*object8, void*preset, int flag);
    virtual unsigned char ExportObjectMorphXml(void*object8, void*name, void*arg);
    virtual unsigned char ExportObjectMorph(void*object8, void*name, int a, int b, int c);
    virtual bool FindObjectsByModelName(void*name, void*outVector);
    virtual void * GetObject(int handle);
    virtual void * GetRenderable(int handle);
    virtual bool DestroyObject(void*objectIface, int batched);
    virtual void vf5C();
    virtual void * GetUnitSphereDeviceMesh();
    virtual void * GetUnitBoxDeviceMesh();
    virtual void ReleaseDeviceResources();
    virtual void PurgeExpired();
    virtual void ExportObjectMeshXml(void*modelName, void*dir, void*name);
    virtual void WriteMeshGroupXml(void*stream, void*name, void*a1, void*a2, void*a3, void*a4, void*a5, void*a6);
    virtual void * OpenMeshXml(void*dir, void*name);
    virtual void CloseMeshXml(void*stream);
    virtual void * FindMesh(void*out, void*name);
    virtual void * FindOrLoadMesh(void*out, void*name, int unused);
    virtual void AddMesh(void*handle);
    virtual void * LoadMesh(void*out, void*name);
    virtual void * FindOrLoadMorph(void*out, void*name, void*device);
    virtual Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> FindObjectBlueprint(const ECBase::ECString& name);
    virtual void AddObjectBlueprint(void* handle);
    virtual Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> LoadObjectBlueprint(const ECBase::ECString& name);
};
}
struct PoolGuard {
    unsigned id;
    PoolGuard(unsigned i) : id(i) { ECMemory::PushPoolId(i); }
    __forceinline ~PoolGuard() throw() { ECMemory::PopPoolId(id); }
};

// FUNCTION: 0x0057B5A0
Graphics::IBaseObject* GraphicsStructures::GraphicsStructuresManager::CreateMergeObjectDirect(const Names& partNames, const std::wstring& objectName, int a3, int pool, int w1, int w2, int w3)
{
    PoolGuard guard(pool);
    const Names* names = &partNames;
    if (names->size() == 0) {
        return 0;
    }
    ECBase::ECDynArray<BP> parts = ECBase::ECDynArray<BP>(0);
    BP cur = BP(0);
    const unsigned n = names->size();
    _ReadWriteBarrier();
    for (unsigned j = 0; j < n; ++j) {
        cur = FindObjectBlueprint((*names)[j]);
        if (cur.target == 0) cur = LoadObjectBlueprint((*names)[j]);
        if (cur.target != 0) parts.push_back(cur);
    }
    void* result;
    if (parts.first != 0 && (parts.last - parts.first) != 0) {
        cur = (0u < (unsigned)(parts.last - parts.first)) ? *parts.first : ECBase::ECDynArray<BP>::s_default;
        parts.erase_at(0);
        void* r = cur.Get()->Instantiate(objectName, w1, w2, w3, &parts);
        result = r ? (char*)r + 8 : 0;
    } else {
        result = 0;
    }
    return static_cast<Graphics::IBaseObject*>(result);
}
