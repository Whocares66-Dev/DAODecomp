// Candidate for 0x00579EB0 GraphicsStructures::GraphicsStructuresManager::CreateCrustObjectDirect

#include <string>
#include "Graphics/IBaseObject.h"


extern const wchar_t g_mmhExtension[];

class String {
public:
    std::wstring ToLowerAscii();
};

#include "ResourceHandle.h"
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}
namespace Stub { class Folded { public: void* Get(); }; }

namespace GraphicsStructures {
class ObjectBlueprint {
public:
    void* InstantiateAsCrust(void* name, void* target, int w1, int w2, int w3);
};
}



namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();
}

class PoolScope { public: unsigned int id; PoolScope(unsigned int i) : id(i) { ECMemory::PushPoolId(i); } ~PoolScope() throw() { ECMemory::PopPoolId(id); } };

namespace Graphics {
class IGraphicsStructuresManager {
public:
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned int *a, unsigned int *b);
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
    virtual void * CreateMergeObjectDirect(void*partNames, void*objectName, int a3, int pool, int w1, int w2, int w3);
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
    virtual Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> FindObjectBlueprint(void* name);
    virtual void AddObjectBlueprint(void* handle);
    virtual Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> LoadObjectBlueprint(void*name);
};
}

// FUNCTION: 0x00579EB0
void * GraphicsStructures::GraphicsStructuresManager::CreateCrustObjectDirect(void* name, void* effectName, Graphics::IBaseObject* target, int a4, int pool, int w1, int w2, int w3)
{
    PoolScope scope(pool);
    if (target != 0) {
        char* p = (char*)target - 8;
        if (((Graphics::IBaseObject*)(p + 8))->GetCrustMap() != 0) {
            std::wstring lowered = ((String*)name)->ToLowerAscii();
            int pos = lowered.find(g_mmhExtension, 0);
            if (pos != -1) lowered = lowered.substr(0, pos);
            Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> handle = FindObjectBlueprint(&lowered);
            if (handle.target == 0) handle = LoadObjectBlueprint(&lowered);
            if (handle.target == 0) return 0;
            {
                void* bp = ((GraphicsStructures::ObjectBlueprint*)((Stub::Folded*)&handle)->Get())->InstantiateAsCrust(effectName, p, w1, w2, w3);
                return bp ? (char*)bp + 8 : 0;
            }
        }
    }
    return 0;
}
