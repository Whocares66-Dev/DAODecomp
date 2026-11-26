#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsTrigger.h"
#include "Stub.h"
#include "Gff4/StructReader.h"

namespace Physics
{
class PhysicsManager
{
public:
    virtual void unk0();
    virtual void unk1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get(); // 0x00819550
};
}

// CClientOptions' byte option at +0x7BC (read through the folded getter Stub::GetByte_0xC); the class header does not
// declare it yet
struct ClientOptions {
    int pad0[0x1ef];
    int field7bc;
};
extern ClientOptions* g_ClientOptions;

// From src/Physics/0x00821AD0_Physics_PhysicsScene_CreateTrigger.cpp
// FUNCTION: 0x00821AD0
Physics::PhysicsTrigger* Physics::PhysicsScene::CreateTrigger(int a, int b)
{
    return new PhysicsTrigger((int)CreateActor((RigidBodyPrototype*)a));
}

// From src/Physics/0x008224F0_Physics_PhysicsScene_SetTriggerReport.cpp
// FUNCTION: 0x008224F0
void Physics::PhysicsScene::SetTriggerReport(int value)
{
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    // the handler at +4, through the folded dword setter Stub::SetDword_0x4
    ((Stub*)&triggerReport)->SetDword_0x4(value);
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}

// From src/Physics/0x00822B10_Physics_PhysicsScene_LoadEnvStatPhys.cpp
// FUNCTION: 0x00822B10
void Physics::PhysicsScene::LoadEnvStatPhys(Gff4::StructReader* in)
{
    if (((Stub*)&g_ClientOptions->field7bc)->GetByte_0xC()) {
        struct ListRef {
            char* a;
            int b;
            int c;
            int d;
            __forceinline void GetData(int& out) const
            {
                if (a != 0 && b != -1)
                    out = (int)a + b + 4;
            }
        } ref;
        Gff4::Field* f1 = in->GetTemplateView(&ref)->FindFieldById(0xc26);
        if (f1 != 0) {
            Gff4::StructReader local20 = in->GetStructField(f1);
            Gff4::Field* f2 = local20.GetTemplateView(&ref)->FindFieldById(0xea0);
            if (f2 != 0) {
                Gff4::StructReader local10 = local20.GetStructField(f2);
                int iVar4 = 0;
                local10.GetListReaderById(&ref, 0xea1);
                ref.GetData(iVar4);
                this->LoadStaticPhysics((void*)iVar4, false);
            }
        }
    }
}
