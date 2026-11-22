#include <windows.h>
#include <time.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "Quaternion.h"

// The scene and tree headers each carry local versions of these support types.
#define Vector3 SceneVector3
#define Vec4 SceneVec4
#define Quaternion SceneQuaternion
#define Vector4f SceneVector4f
// This caller also uses the forest-node overload missing from the scene header.
#define UpdateEmitters() UpdateEmitters(); void AddNode(void*)
#include "Graphics/ISceneInstance.h"
#undef UpdateEmitters
#undef Vector4f
#undef Quaternion
#undef Vec4
#undef Vector3

#define Quaternion TreeQuaternion
#define Vector4f TreeVector4f
#define ISimulatable TreeISimulatable
#include "GraphicsStructures/SpeedTreeInstance.h"
#undef ISimulatable
#undef Vector4f
#undef Quaternion
extern bool g_captureMovie;

class SpeedTreeModel {
public:
    void* CreateInstance();
};

class SpeedTree {
public:
    void* GetModel(unsigned int index);
};

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    char pad0[0x600];
    SpeedTreeForest(void* spec, bool collision);
    void BuildBillboards(bool flag);
    void AddInstance(SpeedTreeInstance* inst);
};
}

namespace Stub {
class Buffer4 {
public:
    int unk;
    char* GetDword_0x0();
};
}

struct ChunkManager {
    char pad0[0x4e0];
    Graphics::ISceneInstance* scene4e0;   // +0x4e0
    char pad1[0x534 - 0x4e4];
    SpeedTree* speedTree;                 // +0x534
};

struct SpeedTreeRecord {
    int modelId;                          // +0x00
    char pad0[0x0c];
    float pos[4];                         // +0x10
    Quaternion quat;                      // +0x20
    float scale;                          // +0x30
    float tint[3];                        // +0x34
    int pad1;
    signed char drawDistance;             // +0x44
    char pad2[0x50 - 0x45];
};

namespace EC {
class CExteriorChunk {
public:
    char pad0[0x14];
    int roomId;                           // +0x14
    char pad1[0x20 - 0x18];
    __m128 boundsPos;                     // +0x20
    Quaternion rot;                       // +0x30
    char pad2[0xe0 - 0x40];
    int flags0E0;                         // +0xe0
    char pad4[0x104 - 0xe4];
    GraphicsStructures::SpeedTreeForest* forest104;   // +0x104
    GraphicsStructures::SpeedTreeForest* forest108;   // +0x108
    Stub::Buffer4 stub10C;                         // +0x10c
    int count110;                         // +0x110
    char pad3[0x308 - 0x114];
    int unk308;                           // +0x308

    void BuildTreeForests(void* chunkManager);
};
}

// FUNCTION: 0x005CBDE0
void EC::CExteriorChunk::BuildTreeForests(void* chunkManager)
{
    ChunkManager* mgr = (ChunkManager*)chunkManager;
    if ((flags0E0 & 1) == 0) {
        SpeedTree* tree = mgr->speedTree;
        if (tree != 0) {
            if (forest104 == 0) {
                forest104 = new GraphicsStructures::SpeedTreeForest(&unk308, false);
            }
            if (forest108 == 0) {
                forest108 = new GraphicsStructures::SpeedTreeForest(&unk308, true);
            }
            unsigned count = count110;
            SpeedTreeRecord* records = (SpeedTreeRecord*)stub10C.GetDword_0x0();
            AxisVector3 position;
            position.x = 0.0f; position.y = 0.0f; position.z = 0.0f;
            Quaternion orient(0.0f, 0.0f, 0.0f, 1.0f);
            srand((unsigned)time(0));
            if (count > 0) {
                for (unsigned i = 0; i < count; ++i) {
                    SpeedTreeRecord* rec = &records[i];
                    void* modelPtr = tree->GetModel(rec->modelId);
                    if (modelPtr != 0) {
                        GraphicsStructures::SpeedTreeInstance* inst =
                            (GraphicsStructures::SpeedTreeInstance*)
                            ((SpeedTreeModel*)modelPtr)->CreateInstance();
                        Quaternion rvOut;
                        Vector3* rv = Quaternion::RotateVector((Vector3*)&rvOut, &rot, (Vector3*)rec->pos);
                        *(__m128*)&position = _mm_add_ps(boundsPos, *(__m128*)rv);
                        orient = Quaternion::Multiply(rec->quat, rot);
                        inst->SetPosition(&position);
                        inst->SetOrientation(&orient);
                        inst->SetScale(rec->scale);
                        int r = rand();
                        int divisor = 100;
                        r = r % divisor;
                        inst->windMatrixOffset = (float)r;
                        inst->SetTint(rec->tint);
                        typedef GraphicsStructures::SpeedTreeInstance Instance;
                        // The x86 caller sign-extends the record byte in its stack slot.
                        typedef void (Instance::*SignedDistanceSetter)(int);
                        SignedDistanceSetter setDistance =
                            reinterpret_cast<SignedDistanceSetter>(&Instance::SetDrawDistance);
                        (inst->*setDistance)(rec->drawDistance);
                        if (roomId != -3) {
                            void* scene = mgr->scene4e0->GetPhysicsScene(0);
                            inst->AttachToPhysicsScene(scene);
                        }
                        int ncol = ((CSpeedTreeRT*)modelPtr)->GetNumCollisionObjects();
                        if (ncol > 0) forest104->AddInstance(inst);
                        else forest108->AddInstance(inst);
                    }
                }
            }
            bool billboard = !g_captureMovie && roomId == -3;
            forest104->BuildBillboards(billboard);
            forest108->BuildBillboards(billboard);
            if (count) {
                flags0E0 |= 1;
                mgr->scene4e0->umbraScene->AddNode(forest104);
                mgr->scene4e0->umbraScene->AddNode(forest108);
            }
        }
    }
}
