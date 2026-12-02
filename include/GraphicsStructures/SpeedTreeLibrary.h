#pragma once
#include <stddef.h>
#include "CSpeedWind.h"
#include "ECBase/ECDynArray.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointer.h"

namespace ECBase
{
class ECString;
}

namespace GraphicsStructures
{
class Mesh;
class SpeedTreeModel;

// The wind block LoadWinds (0x005369C0) reads: the direction's x, y, z
// (+0x0..+0x8), the strength (+0x10, w[4]), the gust strength pair (+0x14,
// +0x18), the gust duration pair (+0x1C, +0x20) and the gust frequency (+0x24)
// passed to CSpeedWind::SetGusting; EC::ChunkManager::LoadTrees (0x005C89B0)
// fills it from the area's CSpeedTreeWind on a 16-aligned frame slot.
struct WindSettings
{
    Math::Vector4f direction; // +0x00
    float strength;           // +0x10
    float gustStrengthMin;    // +0x14
    float gustStrengthMax;    // +0x18
    float gustDurationMin;    // +0x1C
    float gustDurationMax;    // +0x20
    float gustFrequency;      // +0x24
};

// The shared SpeedTree library: the trees' models, wind tables and shared
// meshes. sizeof 0x21C (exe_class.py: {540: 2}; 0x005C8A09), vftable 0x00AF75E4
// (1 slot: scalar deleting dtor 0x005369A0).
class SpeedTreeLibrary
{
  public:
    SpeedTreeLibrary();                                            // 0x005365C0
    virtual ~SpeedTreeLibrary();                                   // slot 0, 0x005369A0 (scalar deleting),
                                                                   // destructor body 0x005352A0
    bool IsAcceptingTrees() const;                                 // 0x0052BF90
    SpeedTreeModel *FindModelByName(const ECBase::ECString &name); // 0x00532E60
    bool AddTree(ECBase::ECString &sptName, float size,
                 float sizeVariance);                                      // 0x00536D30
    bool FinishLoading();                                                  // 0x00537400
    // one shared mesh of a geometry kind from the given trees (0x00537150,
    // FinishLoading's four calls; the result by hidden pointer)
    Multithreading::SynchSafePointer<Mesh> BuildSharedMesh(unsigned int kind, unsigned int vertexCount,
                                                           unsigned int stride,
                                                           ECBase::ECDynArray<SpeedTreeModel *> *trees);
    void LoadWinds(void *windSettings);                                    // 0x005369C0
    void DeleteTransientData(ECBase::ECDynArray<SpeedTreeModel *> &trees); // 0x00531AC0
    SpeedTreeModel *GetModel(unsigned int index);                          // 0x00531B20
    void UpdateModels();                                                   // 0x00532A10
    void UpdateWinds(float dt);                                            // 0x0052ED90

    CSpeedWind winds[5];                                  // +0x004
    CSpeedWind extraWind;                                 // +0x018
    float field1C;                                        // +0x01C
    ECBase::ECDynArray<Math::VectorUA4f> windMatrices[5]; // +0x020
    ECBase::ECDynArray<float> rustleAngles[5];            // +0x070
    ECBase::ECDynArray<float> rockAngles[5];              // +0x0C0
    ECBase::ECDynArray<Math::VectorUA4f> leafAngles[5];   // +0x110
    float windSwayTime[5];                                // +0x160
    Math::Float4 windSway[5];                             // +0x174
    ECBase::ECDynArray<float> windPhases;                 // +0x1C4
    Multithreading::SynchSafePointer<Mesh> branchMesh;    // +0x1D4
    Multithreading::SynchSafePointer<Mesh> frondMesh;     // +0x1DC
    Multithreading::SynchSafePointer<Mesh> leafCardMesh;  // +0x1E4
    Multithreading::SynchSafePointer<Mesh> leafMeshMesh;  // +0x1EC
    ECBase::ECDynArray<SpeedTreeModel *> models;          // +0x1F4
    ECBase::ECDynArray<Math::Float4> billboardTexCoords; // +0x204
    union {
        unsigned int flags; // +0x214
        struct
        {
            unsigned char acceptingTrees : 1;
        };
    };
    unsigned int billboardTexCoordCount; // +0x218

  private:
    bool AddModel(SpeedTreeModel *model, SpeedTreeModel *handle, ECBase::ECString &sptName, float size,
                  float sizeVariance);
};
} // namespace GraphicsStructures
typedef char SpeedTreeLibrary_size[sizeof(GraphicsStructures::SpeedTreeLibrary) == 0x21C ? 1 : -1];
typedef char SpeedTreeLibrary_off[(offsetof(GraphicsStructures::SpeedTreeLibrary, models) == 0x1F4 &&
                                   offsetof(GraphicsStructures::SpeedTreeLibrary, flags) == 0x214 &&
                                   offsetof(GraphicsStructures::SpeedTreeLibrary, windPhases) == 0x1C4)
                                      ? 1
                                      : -1];
