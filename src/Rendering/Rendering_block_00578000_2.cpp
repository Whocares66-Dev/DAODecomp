#include "GraphicsStructures/DependencyList.h"
#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Math/Matrix4x4f.h"

namespace Multithreading {
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned int *a, unsigned int *b);
    virtual void * CreateObjectFromArgs(void*name, void*name2, int a, int b, int c, void*name3, void*variant);
    virtual void * CreateObject(void*objectParams);
    virtual void * CreateObjectDirect(void*name, void*objectName, int a3, int pool, int w1, int w2, int w3, void*replaceNode, void*variant, void*lightmaps);
    virtual void * CreateCrustObject(void*name, void*name2, int a3, int a4, int a5, int a6);
    virtual void * CreateCrustObjectDirect(void*name, void*effectName, void*target, int a4, int pool, int w1, int w2, int w3);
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
    virtual Multithreading::SynchSafePointer<void> FindMesh(void*name);
    virtual Multithreading::SynchSafePointer<void> FindOrLoadMesh(void*name, int unused);
    virtual void AddMesh(void*handle);
    virtual Multithreading::SynchSafePointer<void> LoadMesh(void*name);
    virtual void * FindOrLoadMorph(void*out, void*name, void*device);
};
}

// From src/Rendering/0x005796A0_GraphicsStructures_DependencyList_DependencyList.cpp
// FUNCTION: 0x005796A0
GraphicsStructures::DependencyList::DependencyList()
{
}

// From src/Rendering/0x00579960_GraphicsStructures_GraphicsStructuresManager_FindOrLoadMesh.cpp
// FUNCTION: 0x00579960
Multithreading::SynchSafePointer<void> GraphicsStructures::GraphicsStructuresManager::FindOrLoadMesh(void* name, int unused)
{
    Multithreading::SynchSafePointer<void> local = this->FindMesh(name);
    if (local.target != 0) {
        return local;
    }
    return this->LoadMesh(name);
}

// From src/Rendering/0x0057BA30_GraphicsStructures_ObjectNodeCrust_UpdateWorldTransform.cpp
// FUNCTION: 0x0057BA30
void GraphicsStructures::ObjectNodeCrust::UpdateWorldTransform(void* a, void* b, void* c)
{
    if (attachDependency != 0) {
        reinterpret_cast<Dependency*>(attachDependency)->Update();
        float s = owner->GetScale();
        Math::Vector4f scale;
        scale.x = s;
        scale.y = s;
        scale.z = s;
        unsigned int count = children.size();
        for (unsigned int i = 0; i < count; ++i) {
            Math::Matrix4x4f inv;
            Math::Matrix4x4f tmp;
            children[i]->UpdateWorldTransform(
                &worldMatrix,
                &unk20,
                Math::Matrix4x4f::Multiply(&tmp, &modelSpaceMatrix, reinterpret_cast<Math::Matrix4x4f*>(worldMatrix.InverseScaled(inv.Floats(), &scale.x))));
        }
    } else {
        ObjectNode::UpdateWorldTransform(a, b, c);
    }
}
