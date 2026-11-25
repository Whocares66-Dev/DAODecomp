#include "Physics/PhysicsScene.h"
#include "Gff4/StructReader.h"
#include "Stub.h"

// CClientOptions' byte option at +0x7BC (read through the folded getter Stub::GetByte_0xC); the class header does not
// declare it yet
struct ClientOptions {
    int pad0[0x1ef];
    int field7bc;
};
extern ClientOptions* g_ClientOptions;

// FUNCTION: 0x00822B10
void Physics::PhysicsScene::LoadEnvStatPhys(Gff4::StructReader* in)
{
    if (((Stub*)&g_ClientOptions->field7bc)->GetByte_0xC()) {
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
                this->LoadStaticPhysics((void*)iVar4, false);
            }
        }
    }
}