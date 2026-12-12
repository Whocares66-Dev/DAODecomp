#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Core/ListQueue.h"
#include "Math/Vector4f.h"
#include "GraphicsStructures/ModelExport.h"

namespace Graphics
{
class GraphicsDriver;
}
namespace FacialAnimation
{
class FacialAnimationBlueprint;
}
namespace GraphicsStructures
{
class Mesh;
class ObjectNodeBlueprint;
class Object;

// A loaded model's blueprint: 0x160 bytes (0x00595EF0 push 0x160 before
// operator new, then the constructor 0x00568A30). RTTI: IMemoryFootprint at +0
// (vftable 0x00AF9CA8), SynchSafePointerList<ObjectBlueprint> at +4 (vbtable
// 0x00AF9CB0), its SynchSafePointerListBase virtual at +0x120. Fields from
// structs.csv.
class ObjectBlueprint : public Multithreading::SynchSafePointerList<ObjectBlueprint>, public Graphics::IMemoryFootprint
{
  public:
    ObjectBlueprint();                                       // 0x00568A30
    virtual ~ObjectBlueprint();                              // 0x00567E90
    virtual void GetMemoryFootprint(int *total, int *video); // 0x00565F70
    // the mesh at index, else the first, else the array's static default
    // (0x00C31C1C)
    Multithreading::SynchSafePointer<Mesh> *GetMesh(unsigned int index); // 0x00565F10
    ObjectNodeBlueprint *FindNodeByName(const ECBase::ECString &name); // 0x00567BE0 (breadth first over the node tree)
    bool ExpandObjectBounds(Object *object, char **placement);         // 0x00566410
    void BuildExportValues(Object *object);                            // 0x005665B0
    Object *InstantiateAsCrust(const ECBase::ECString &objectName, Object *crustTarget, unsigned a, unsigned b,
                               unsigned c); // 0x00567F80
    // 0x00568590 (ret 0x14): a new Object of this blueprint. Object::CreateCopy
    // 0x0054FE20 passes its name argument, its +0x30 and +0x38 (the Object
    // constructor's second and fourth arguments), 0, and an empty parts array
    // (built by the ECDynArray<SynchSafePointer> constructor 0x004FC640), and
    // uses the result as an Object.
    Object *Instantiate(const ECBase::ECString &name, unsigned int a, unsigned int b, int c,
                        const ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> > &parts);

    ECBase::ECString name;                                              // +0x08 the model's name
    ECBase::ECDynArray<ECBase::ECString> meshNames;                     // +0x24
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > meshes; // +0x34
    ObjectNodeBlueprint *rootNodeBlueprint;                             // +0x44
    Graphics::GraphicsDriver *driver;                                   // +0x48 (BuildTriangleMeshBlueprint 0x0055752F)
    ECBase::ECString faceFxActorName;                                   // +0x4C
    FacialAnimation::FacialAnimationBlueprint *faceFxActor;                                                  // +0x68
    int isReady;                                                        // +0x6C (1 after the constructor)
    long instanceCount;                                                 // +0x70
    unsigned int intArraySize;                                          // +0x74
    bool sortExportValues;                                              // +0x78
    unsigned int exportValueCount;                                      // +0x7C
    ECBase::ECDynArray<ModelExport> exports;                            // +0x80
    bool hasRemoteMaterial;                                             // +0x90
    bool remoteMaterialInvertFresnel;                                   // +0x91
    float remoteMaterialFresnelFalloff;                                 // +0x94
    int unk98[2];                                                       // +0x98
    Math::Vector4f remoteMaterialTint;                                  // +0xA0
    ECBase::ECString remoteMaterialDecal;                               // +0xB0
    float remoteMaterialAlpha;                                          // +0xCC
    float presimulateTime;                                              // +0xD0
    int unkD4[3];                                                       // +0xD4
    Math::Vector4f boxMin;                                              // +0xE0
    Math::Vector4f boxMax;                                              // +0xF0
    float volume;                                                       // +0x100
    Core::ListQueue<int> unk104;                                        // +0x104
};
} // namespace GraphicsStructures
