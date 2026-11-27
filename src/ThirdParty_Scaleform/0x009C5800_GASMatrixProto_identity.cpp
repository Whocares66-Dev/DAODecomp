// Candidate for 0x009C5800 GASMatrixProto::identity. Check: python tools/daocheck.py <this file>

#include "gfx/GMatrix2D.h"

struct FUN_00982E40 {
    int pad0[6];
    int unk18;
    void Run(int, int, int);
};

struct FUN_00982E20 {
    bool Test(int);
};

struct FUN_009C4DF0 {
    void Run(int, GMatrix2D*);
};

class GASMatrixProto {
public:
    static void identity(void* param_1);
};

// FUNCTION: 0x009C5800
void GASMatrixProto::identity(void* param_1)
{
    if (!((FUN_00982E20*)param_1)->Test(0xf)) {
        ((FUN_00982E40*)param_1)->Run((int)"Matrix", 0, 0);
        return;
    }
    int next = ((int*)param_1)[2];
    if (next != 0) {
        FUN_009C4DF0* self = (FUN_009C4DF0*)(next - 0x10);
        if (self != 0) {
            GMatrix2D local;
            local.SetIdentity();
            self->Run(((int*)param_1)[6], &local);
        }
    }
}
