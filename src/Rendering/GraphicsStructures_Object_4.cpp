#include "GraphicsStructures/Object.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Multithreading/SynchSafePointer.h"
#include <vector>
#include "GraphicsStructures/ObjectNode.h"
#include "Core/ListQueue.h"

namespace GraphicsStructures {
// No header yet (vftable 0x00AFA474, named by the address library): the slots up to the one this calls.
// Slot 36 FindOrLoadMorph 0x0057ADA0: the morph by name for the current driver, by value (hidden return pointer).
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual ~GraphicsStructuresManager();                 // slot 0
    virtual void GetMemoryFootprint();                    // slot 1
    virtual void CreateObjectFromArgs();                  // slot 2
    virtual void CreateObject();                          // slot 3
    virtual void CreateObjectDirect();                    // slot 4
    virtual void CreateCrustObject();                     // slot 5
    virtual void CreateCrustObjectDirect();               // slot 6
    virtual void CreatePolygonObject();                   // slot 7
    virtual void RegisterObject();                        // slot 8
    virtual void UnregisterObject();                      // slot 9
    virtual void FindByName();                            // slot 10
    virtual void CreateMergeObject();                     // slot 11
    virtual void CreateMergeObjectDirect();               // slot 12
    virtual void CreateMergeObjectWithMorph();            // slot 13
    virtual void ApplyLightmapToExistingModel();          // slot 14
    virtual void GetMorph();                              // slot 15
    virtual void AddObjectMorphTargets();                 // slot 16
    virtual void ExportObjectMorphXml();                  // slot 17
    virtual void ExportObjectMorph();                     // slot 18
    virtual void FindObjectsByModelName();                // slot 19
    virtual void GetObject();                             // slot 20
    virtual void GetRenderable();                         // slot 21
    virtual void DestroyObject();                         // slot 22
    virtual void vf5C();                                  // slot 23
    virtual void GetUnitSphereDeviceMesh();               // slot 24
    virtual void GetUnitBoxDeviceMesh();                  // slot 25
    virtual void ReleaseDeviceResources();                // slot 26
    virtual void PurgeExpired();                          // slot 27
    virtual void ExportObjectMeshXml();                   // slot 28
    virtual void WriteMeshGroupXml();                     // slot 29
    virtual void OpenMeshXml();                           // slot 30
    virtual void CloseMeshXml();                          // slot 31
    virtual void FindMesh();                              // slot 32
    virtual void FindOrLoadMesh();                        // slot 33
    virtual void AddMesh();                               // slot 34
    virtual void LoadMesh();                              // slot 35
    virtual Multithreading::SynchSafePointer<Morph> FindOrLoadMorph(const void* name, Graphics::GraphicsDriver* device);  // slot 36
};
}

// the exe loads the manager's slot before the driver's call: the manager passes through an inline call
static __forceinline GraphicsStructures::GraphicsStructuresManager* Identity(GraphicsStructures::GraphicsStructuresManager* manager) { return manager; }

template<> void std::vector<unsigned int>::push_back(const unsigned int&);
// the queue's push_back is out of line (0x0054B3E0), as the exe calls it
template<> void std::list<unsigned int>::push_back(const unsigned int&);

class Filter { public: virtual void vf0(); virtual bool Match(GraphicsStructures::ObjectNode*); };
namespace GraphicsStructures {
struct MemoryFootprint {
 // the element range through the vector's own checked iterators
 static __forceinline ObjectNode** begin(ECBase::ECDynArray<ObjectNode*>* c) {
  if (c->size()>0) return &*c->begin();
  return 0;
 }
 static __forceinline ObjectNode** end(ECBase::ECDynArray<ObjectNode*>* c) {
  if (c->size()>0) return &*(c->end()-1)+1;
  return 0;
 }
};
}

namespace GraphicsStructures {
static __forceinline ObjectNode** ChildrenBegin(ECBase::ECDynArray<ObjectNode*>& children)
{
    if (children.size()) return &*children.begin();
    return 0;
}

static __forceinline ObjectNode** ChildrenEnd(ECBase::ECDynArray<ObjectNode*>& children)
{
    return children.size() ? &*(children.end() - 1) + 1 : 0;
}
}

// From src/Rendering/0x0054A2E0_GraphicsStructures_Object_ApplyMorphByName.cpp
// FUNCTION: 0x0054A2E0
bool GraphicsStructures::Object::ApplyMorphByName(const void* morphName, int morphArg)
{
    GraphicsStructuresManager* manager;
    D3DDriver::D3DGraphicsDriverManager* driverManager = D3DDriver::D3DGraphicsDriverManager::Get();
    manager = GraphicsStructuresManager::Get();
    Multithreading::SynchSafePointer<Morph> morph = Identity(manager)->FindOrLoadMorph(morphName, driverManager->GetCurrentDriver());
    if (!morph.IsValid()) {
        return false;
    }
    return SetMorph(&morph, morphArg);
}

// From src/Rendering/0x0054B4A0_GraphicsStructures_Object_CollectNodes.cpp
// FUNCTION: 0x0054B4A0
bool GraphicsStructures::Object::CollectNodes(void* filterArg,std::vector<unsigned int>* outNodes) {
 unsigned before=outNodes->size();

 Core::ListQueue<unsigned int> queue(0);
 ObjectNode* current=rootNode;
 ObjectNode* node=current;
 while(current) {
  if(static_cast<Filter*>(filterArg)->Match(current)) outNodes->push_back((const unsigned int&)node);
  ECBase::ECDynArray<ObjectNode*>* fp=&current->children;
  ObjectNode** value=MemoryFootprint::begin(fp);
  while(value!=MemoryFootprint::end(fp)) { queue.push_back((const unsigned int&)*value); ++value; }
  current=(ObjectNode*)queue.PopFront(); node=current;
 }
 return before!=outNodes->size();
}

// From src/Rendering/0x0054BBC0_GraphicsStructures_Object_GetUsePointCount.cpp
// FUNCTION: 0x0054BBC0
unsigned int GraphicsStructures::Object::GetUsePointCount()
{
    if (!usePointsBuilt) {
        for (ObjectNode** it = ChildrenBegin(rootNode->children); it != ChildrenEnd(rootNode->children); ++it) {
            if ((*it)->GetKind() == 0xf)
                reinterpret_cast<ECBase::ECDynArray<unsigned>*>(&usePointNodes)->push_back(*reinterpret_cast<unsigned*>(it));
        }
        usePointsBuilt = true;
    }
    return reinterpret_cast<ECBase::ECDynArray<unsigned>*>(&usePointNodes)->size();
}
