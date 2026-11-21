namespace Stub {
struct Stub {
    bool GetByte_0xC();
};
}

struct ClientOptions {
    int pad0[0x1ef];
    int field7bc;
};
extern ClientOptions* g_ClientOptions;

namespace Gff4 {
struct Field;
struct TemplateView {
    Field* FindFieldById(unsigned int fieldId);
};
struct StructReader {
    int pad0[2];
    unsigned int typeIndex;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    StructReader GetStructField(Field* field);
    void* GetListReaderById(void* out, unsigned int id);
};
}

namespace Physics {
class PhysicsScene {
public:
    virtual ~PhysicsScene() {}
    virtual void CreatePhysicsObject();
    virtual void CreateTrigger();
    virtual void CreateController();
    virtual void RaycastClosestSegment();
    virtual void RaycastClosestSegmentMasked();
    virtual void RaycastAllSegment();
    virtual void RaycastClosestRay();
    virtual void RaycastAllRay();
    virtual void RaycastAnySegment();
    virtual void RaycastAnyRay();
    virtual void RaycastActor();
    virtual void OverlapSphere();
    virtual void OverlapCapsule();
    virtual void OverlapBox();
    virtual void SweepCapsule();
    virtual void SweepBox();
    virtual void CreateMaterial();
    virtual void ReleaseMaterial();
    virtual void ReleaseMaterialAndPrototype();
    virtual void ReleaseAllMaterials();
    virtual void EnableSimulation();
    virtual void DisableSimulation();
    virtual bool IsSimulationEnabled();
    virtual void Pause();
    virtual void Resume();
    virtual void SetTriggerReport(int value);
    virtual bool vfunction28();
    virtual void vfunction29(bool value);
    virtual void SetMuteActorPoseErrors(bool value);
    virtual void GetPromoteStaticToKinematic();
    virtual void SetPromoteStaticToKinematic(bool value);
    virtual void GetContacts();
    virtual void GetFilteredContacts(void* out);
    virtual void LoadEnvStatPhys(Gff4::StructReader* in);
    virtual void SaveStaticPhysics();
    virtual void LoadStaticPhysics(int offset, bool flag);
    virtual bool IsStaticPhysicsLoaded();
    virtual void Step();
};
}

// FUNCTION: 0x00822B10
namespace Physics {
void PhysicsScene::LoadEnvStatPhys(Gff4::StructReader* in)
{
    if (((Stub::Stub*)&g_ClientOptions->field7bc)->GetByte_0xC()) {
        struct ListRef { char* a; int b; int c; int d; __forceinline void GetData(int& out) const { if(a != 0 && b != -1) out = (int)a + b + 4; } } ref;
        Gff4::Field* f1 = in->GetTemplateView(&ref)->FindFieldById(0xc26);
        if (f1 != 0) {
            Gff4::StructReader local20 = in->GetStructField(f1);
            Gff4::Field* f2 = local20.GetTemplateView(&ref)->FindFieldById(0xea0);
            if (f2 != 0) {
                Gff4::StructReader local10 = local20.GetStructField(f2);
                int iVar4 = 0;
                local10.GetListReaderById(&ref, 0xea1);
                ref.GetData(iVar4);
                this->LoadStaticPhysics(iVar4, false);
            }
        }
    }
}
}
