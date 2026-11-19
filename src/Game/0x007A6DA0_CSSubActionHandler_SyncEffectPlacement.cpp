// Candidate for 0x007A6DA0 CSSubActionHandler::SyncEffectPlacement.
#include <xmmintrin.h>

class CGameEffect {
public:
    bool IsHolderCreator(CGameEffect* effect);
    int SyncPartner(CGameEffect* effect);
};

class SyncAlign {
public:
    void SetDwarfOffsetFromTable(unsigned int tableId, int rowId, unsigned int creatureId);
};

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
};

class CDataArrays {
public:
    Vector3* GetVector(unsigned int index);
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
};

class CSSubActionHandler {
public:
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();
    virtual void vf0C();
    virtual void* vf10();
    int pad0[0x11];
    void **handlers;
    static void __cdecl ComputeClipPlacement(CSSubActionHandler* self, void* clip, void* out);
    static void __cdecl SyncEffectPlacement(CSSubActionHandler* self, void* p3, void* out);
};

struct ClipArgs {
    int partner;              // 0x00
    unsigned char holder;     // 0x04
    unsigned char p5, p6, p7;
    int tableId;              // 0x08
    int rowId;                // 0x0c
    unsigned char zeroB;      // 0x10
    unsigned char p11, p12, p13;
    float f2;                 // 0x14
    float f0;                 // 0x18
    int pad1C;                // 0x1c
    Vector3 vec;              // 0x20
    unsigned char b1;         // 0x30
    unsigned char b2;         // 0x31
    unsigned char p32, p33;
    int pad34;                // 0x34
    float zf;                 // 0x38
};

// FUNCTION: 0x007A6DA0
void __cdecl CSSubActionHandler::SyncEffectPlacement(CSSubActionHandler* self, void* p3, void* out)
{
    ClipArgs a;
    a.zf = 0.0f;
    a.zeroB = 0;
    a.pad34 = 0;
    a.holder = ((CGameEffect*)((char*)self + 0x70))->IsHolderCreator((CGameEffect*)p3);
    int partner = ((CGameEffect*)((char*)self + 0x70))->SyncPartner((CGameEffect*)p3);
    a.partner = partner;
    a.rowId = *(int*)((char*)p3 + 0x44);
    a.tableId = 0x65;
    if (a.holder) {
        char* actor = (char*)self->vf10();
        if (actor) {
            SyncAlign* al = (SyncAlign*)(actor + 0x744);
            char* sub = *(char**)((char*)al + 0xc);
            if (sub) {
                *(float*)(sub + 0x14) = 1.0f;
            }
            al->SetDwarfOffsetFromTable(0x65, a.rowId, partner);
        }
    }
    CDataArrays* arr = (CDataArrays*)((char*)p3 + 0x54);
    a.f2 = arr->GetFloat(2);
    a.b1 = arr->GetInteger(1) == 1;
    a.f0 = arr->GetFloat(0);
    a.b2 = arr->GetInteger(1) == 2;
    *(__m128*)&a.vec = *(__m128*)arr->GetVector(2);
    ComputeClipPlacement(self, &a, out);
}
