#pragma once
namespace GUI { class HeadPreset; }
class WideStringStream;
// GraphicsStructures::GraphicsStructuresManager, read from the exe.
// Size 0xF4: Create 0x0057B250 allocates `push 0xF4; call 0x00413660` and runs
// the constructor 0x0057B150; the one instance is s_instance 0x00C31D88 (Get
// 0x00572500 returns it, Destroy 0x00572510 calls slot 0 with 1 and clears it).
// Bases (RTTI): IMemoryFootprint, IGraphicsStructuresManager, then this class;
// one vftable 0x00AFA474 of 42 slots. Slot names are the address library's
// names of the slot targets.
#include "Graphics/IGraphicsStructuresManager.h"
#include "GraphicsStructures/DependencyList.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/Mutex.h"
#include "ChunkPool.h"
#include "Renderer/LightState.h"
#include <stddef.h>
#include <iosfwd>
namespace Math { class Vector4f; }
namespace Graphics { class ISceneInstance; }
namespace Graphics { class Batch; }
namespace Graphics { class GraphicsDriver; }

// the Windows SDK's GetObject macro (wingdi.h, pulled in by Mutex.h) would
// rename the member GetObject
#ifdef GetObject
#undef GetObject
#endif

namespace Renderer
{
class LightState;
}
namespace Graphics
{
class IBaseObject;
}
namespace ECBase
{
class ECString;
}

namespace Math
{
class Point4f;
}

namespace GraphicsStructures
{
class ObjectParams;
class Mesh;
template <class T> class Array;
class Morph;
class ObjectBlueprint;
class Object;

class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager
{
  public:
    GraphicsStructuresManager();          // 0x0057B150
    virtual ~GraphicsStructuresManager(); // slot 0, scalar deleting destructor
                                          // 0x0057A530; body 0x00579710
    // slot 1, 0x00573A00 (ret 8): locks the mutex and walks the mesh (+0x58),
    // blueprint (+0x68) and object (+0x78) arrays, calling each element's
    // footprint slot
    virtual void GetMemoryFootprint(int *total, int *other);
    virtual Graphics::IBaseObject *CreateObjectFromArgs(const ECBase::ECString *name, const ECBase::ECString *name2, int a, int b, int c, ECBase::ECString *name3,
                                       ECBase::ECString *variant); // slot 2, 0x005784A0 (ret 0x1C)
    virtual Graphics::IBaseObject *CreateObject(ObjectParams *objectParams);    // slot 3, 0x00578340 (ret 4)
    virtual Graphics::IBaseObject *CreateObjectDirect(const ECBase::ECString *name, const ECBase::ECString *objectName, int a3, int pool, int w1, int w2, int w3,
                                     ECBase::ECString *replaceNode, ECBase::ECString *variant,
                                     void *lightmaps); // slot 4, 0x0057B370 (ret 0x28)
    virtual Graphics::IBaseObject *CreateCrustObject(ECBase::ECString *name, ECBase::ECString *name2, Graphics::IBaseObject * a3, int a4, int a5,
                                    int a6); // slot 5, 0x005733C0 (ret 0x18)
    virtual Graphics::IBaseObject *CreateCrustObjectDirect(ECBase::ECString *name, ECBase::ECString *effectName, Graphics::IBaseObject *target, int a4, int pool,
                                          int w1, int w2, int w3); // slot 6, 0x00579EB0 (ret 0x20)
    virtual void *CreatePolygonObject(void *points, unsigned int count, Math::Vector4f *a,
                                      Math::Vector4f *b);    // slot 7, 0x005785B0 (ret 0x10)
    virtual void RegisterObject(Graphics::IBaseObject *object);   // slot 8, 0x00578700: under the mutex, push_back on +0x78
    virtual void UnregisterObject(Graphics::IBaseObject *object); // slot 9, 0x00575250: under the
                                                 // mutex, RemoveValue on +0x78
    virtual Graphics::IBaseObject *FindByName(ECBase::ECString *name);        // slot 10, 0x005738F0: walks +0x78
                                                 // comparing names with EqualsNoCase
    virtual Graphics::IBaseObject *CreateMergeObject(ECBase::ECDynArray<ECBase::ECString> *a, const ECBase::ECString &name, int c, int d,
                                    int e); // slot 11, 0x005771B0 (ret 0x14): the second argument is read as
                                            // a string (ConstructMergeObjectTask::Reset);
                                            // GUI::ComposeMorphTask::ReloadPartModel 0x00800749 passes an
                                            // ECString built from L"" (0x004C2480) and destroyed after the
                                            // call (0x004C0DB0)
    virtual Graphics::IBaseObject *CreateMergeObjectDirect(ECBase::ECDynArray<ECBase::ECString> *partNames, const ECBase::ECString *objectName, int a3, int pool, int w1, int w2,
                                          int w3); // slot 12, 0x0057B5A0 (ret 0x1C)
    virtual void *CreateMergeObjectWithMorph(ECBase::ECString *name, ECBase::ECString * a, int b, int c,
                                             int d); // slot 13, 0x00575170 (ret 0x14)
    virtual void ApplyLightmapToExistingModel(Graphics::IBaseObject *object, void *block, int a3,
                                              int pool);                  // slot 14, 0x00573880 (ret 0x10)
    virtual Multithreading::SynchSafePointer<Morph> GetMorph(ECBase::ECString *name); // slot 15, 0x00579A30 (ret 8): a morph by
                                                                          // name through slot 36
    virtual unsigned char AddObjectMorphTargets(Graphics::IBaseObject *object8, const ECBase::ECString &name,
                                                GUI::HeadPreset *preset); // slot 16, 0x0057AFB0 (ret 0xC): passes name and preset
                                                               // on to the object's IBaseObject slot 52 AddMorphTargets
                                                               // (0x0057B010-0x0057B024); ComposeMorphTask::Execute
                                                               // 0x00802F6E pushes &headPreset, the address of
                                                               // WideStringStream::str's ECString, object+8
    virtual unsigned char ExportObjectMorphXml(Graphics::IBaseObject *object8, ECBase::ECString *name,
                                               WideStringStream *arg); // slot 17, 0x0057A0A0 (ret 0xC)
    virtual unsigned char ExportObjectMorph(Graphics::IBaseObject *object8, ECBase::ECString *name, unsigned int platformTag, unsigned char **outData,
                                            unsigned int *outSize); // slot 18, 0x0057A180 (ret 0x14)
    virtual bool FindObjectsByModelName(ECBase::ECString *name,
                                        ECBase::ECDynArray<Graphics::IBaseObject *> *outVector); // slot 19, 0x00578780 (ret 8)
    virtual void *GetObject(ECBase::ECString * handle);                  // slot 20, 0x00572590 (ret 4): calls this->slot 10
                                                          // (FindByName) and returns the result minus 8
    virtual void *GetRenderable(ECBase::ECString * handle);              // slot 21, 0x005725B0 (ret 4)
    virtual bool DestroyObject(Graphics::IBaseObject *objectIface,
                               Graphics::ISceneInstance * batched); // slot 22, 0x00572530 (ret 8)
    virtual void vf23();                     // slot 23, folded no op 0x005BDCF0 (a plain ret; the
                                             // address library calls it a folded no-op)
    virtual Graphics::Batch *GetUnitSphereDeviceMesh(); // slot 24, 0x00573010: unitSphereDeviceMesh, made
                                             // by CreateSphereDeviceMesh(centre 0, radius 1, 8)
    virtual Graphics::Batch *GetUnitBoxDeviceMesh();    // slot 25, 0x00573060: unitBoxDeviceMesh
    virtual void ReleaseDeviceResources();   // slot 26, 0x00575110: releases both through the
                                             // submit driver's slot 27, then jumps to
                                             // LightStatePool::ReleaseAll 0x00574EF0
    virtual void PurgeExpired();             // slot 27, 0x0057ABC0
    virtual void ExportObjectMeshXml(const ECBase::ECString *modelName, ECBase::ECString *dir,
                                     ECBase::ECString *name); // slot 28, 0x00577B70 (ret 0xC)
    virtual void WriteMeshGroupXml(std::wofstream *stream, ECBase::ECString *name, Array<Math::Point4f> *positions,
                                   Array<Math::Point4f> *normals, Array<Math::Point4f> *tangents,
                                   Array<Math::Point4f> *binormals, Array<Array<Math::Point4f> > *texCoords,
                                   ECBase::ECDynArray<unsigned int> *a6); // slot 29, 0x00578B90 (ret 0x20)
    virtual std::wofstream *OpenMeshXml(const ECBase::ECString &dir,
                              const ECBase::ECString &name); // slot 30, 0x005788B0 (ret 8)
    virtual void CloseMeshXml(std::wofstream *stream);                 // slot 31, 0x00579300 (ret 4)
    virtual Multithreading::SynchSafePointer<Mesh> FindMesh(
        ECBase::ECString *name); // slot 32, 0x005797C0 (ret 8): walks +0x58 under the mutex
    virtual Multithreading::SynchSafePointer<Mesh> FindOrLoadMesh(ECBase::ECString *name,
                                                                  Graphics::GraphicsDriver *unused); // slot 33, 0x00579960 (ret 0xC; the
                                                                               // third argument is not read)
    virtual void AddMesh(Multithreading::SynchSafePointer<Mesh> *handle); // slot 34, 0x0057AD10 (ret 4): push_back on +0x58 then
                                        // MakeWeak on the new last element
    virtual Multithreading::SynchSafePointer<Mesh> LoadMesh(ECBase::ECString *name); // slot 35, 0x00579A70 (ret 8)
    virtual Multithreading::SynchSafePointer<Morph> FindOrLoadMorph(
        ECBase::ECString *name,
        Graphics::GraphicsDriver *device); // slot 36, 0x0057ADA0 (ret 0xC): walks +0x48
    virtual Multithreading::SynchSafePointer<ObjectBlueprint> FindObjectBlueprint(
        const ECBase::ECString *name);                               // slot 37, 0x00579D20: walks +0x68
    virtual void AddObjectBlueprint(Multithreading::SynchSafePointer<ObjectBlueprint> *handle); // slot 38, 0x0057B2D0 (ret 4):
                                                   // push_back on +0x68, MakeWeak
    virtual Multithreading::SynchSafePointer<ObjectBlueprint> LoadObjectBlueprint(
        const ECBase::ECString *name);                               // slot 39, 0x0057A6F0 (ret 8)
    virtual void SetMaterialGlobalFlag(bool flag); // slot 40, 0x00572610 (ret 4): calls the free setter
                                                   // 0x00503120 (the library names this slot's target
                                                   // Graphics::SetMaterialGlobalFlag)
    virtual unsigned char GetMaterialGlobalFlag(); // slot 41, 0x00572620: jumps to the free getter
                                                   // 0x00503130 (the library:
                                                   // Graphics::GetMaterialGlobalFlag)

    static GraphicsStructuresManager *Create();               // 0x0057B250 (cdecl, no arguments)
    static void Destroy();                                    // 0x00572510
    static GraphicsStructuresManager *Get();                  // 0x00572500: the s_instance pointer
    void ReplaceFirstMeshNode(Graphics::IBaseObject *objectIface, ECBase::ECString *mesh); // 0x005725D0
    Renderer::LightState *AcquireLightState();                // 0x005794E0 (folded adjustor thunk to
                                                              // LightStatePool::AcquireConstructed)
    void ReleaseLightState(Renderer::LightState *lightState);                 // 0x005752D0 (ret 4)

    static GraphicsStructuresManager *s_instance; // 0x00C31D88

    DependencyList dependencies; // +0x04, size 0x44: constructor 0x0057B150 builds it with
                                 // 0x005796A0, then Load(L"modelhierarchies.fdl", string at
                                 // 0x00AFA51C))
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Morph> > morphs; // +0x48 (ctor 0x004FC640(0); slot 36 walks
                                                                         // +0x4C/+0x50, 8-byte elements)
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> >
        meshes; // +0x58 (AddMesh `add esi,0x58`; FindMesh walks +0x5C/+0x60)
    ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >
        objectBlueprints;                 // +0x68 (AddObjectBlueprint; FindObjectBlueprint walks
                                          // +0x6C/+0x70)
    ECBase::ECDynArray<Graphics::IBaseObject *> objects; // +0x78 (ctor 0x0040D610(0); RegisterObject push_back,
                                          // FindByName walks +0x7C/+0x80 with a 4-byte stride)
    Multithreading::Mutex mutex;          // +0x88 (ctor 0x004CB280(1, 0); 0x20 bytes): taken by a ScopedLock
                                          // in every slot that touches the arrays
    Graphics::Batch *unitSphereDeviceMesh;           // +0xA8 (zeroed by the ctor; slot 24 fills it)
    Graphics::Batch *unitBoxDeviceMesh;              // +0xAC (zeroed by the ctor; slot 25 fills it)
    // +0xB0, 0x44 bytes: ChunkPool<Renderer::LightStateOwner>, built `push 500 (0x1F4); call
    // 0x005793F0` (two vectors, a count at +0x20, a Mutex at +0x24).
    ChunkPool<Renderer::LightStateOwner> lightStatePool;
};

// The three free entry points of the manager (0x005557F0, 0x00555800, 0x00555810): each jumps to the static
// member of the same purpose.
GraphicsStructuresManager *CreateManager();
void DestroyManager();
GraphicsStructuresManager *GetManager();
} // namespace GraphicsStructures
GraphicsStructures::GraphicsStructuresManager *GetGraphicsStructures(); // 0x007B1730

typedef char GraphicsStructures__GraphicsStructuresManager_off_dependencies
    [offsetof(GraphicsStructures::GraphicsStructuresManager, dependencies) == 0x4 ? 1 : -1];
typedef char GraphicsStructures__GraphicsStructuresManager_off_morphs
    [offsetof(GraphicsStructures::GraphicsStructuresManager, morphs) == 0x48 ? 1 : -1];
typedef char GraphicsStructures__GraphicsStructuresManager_off_meshes
    [offsetof(GraphicsStructures::GraphicsStructuresManager, meshes) == 0x58 ? 1 : -1];
typedef char GraphicsStructures__GraphicsStructuresManager_off_objectBlueprints
    [offsetof(GraphicsStructures::GraphicsStructuresManager, objectBlueprints) == 0x68 ? 1 : -1];
typedef char GraphicsStructures__GraphicsStructuresManager_off_objects
    [offsetof(GraphicsStructures::GraphicsStructuresManager, objects) == 0x78 ? 1 : -1];
typedef char GraphicsStructures__GraphicsStructuresManager_off_mutex
    [offsetof(GraphicsStructures::GraphicsStructuresManager, mutex) == 0x88 ? 1 : -1];
typedef char GraphicsStructures__GraphicsStructuresManager_off_unitSphereDeviceMesh
    [offsetof(GraphicsStructures::GraphicsStructuresManager, unitSphereDeviceMesh) == 0xA8 ? 1 : -1];
typedef char GraphicsStructures__GraphicsStructuresManager_off_lightStatePool
    [offsetof(GraphicsStructures::GraphicsStructuresManager, lightStatePool) == 0xB0 ? 1 : -1];
typedef char GraphicsStructures__GraphicsStructuresManager_size
    [sizeof(GraphicsStructures::GraphicsStructuresManager) == 0xF4 ? 1 : -1];
