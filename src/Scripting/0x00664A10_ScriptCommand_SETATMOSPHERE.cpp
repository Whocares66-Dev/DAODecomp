#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
// best attempt, score 170 (0 = match), GPT-6.1 Terra (Codex): Best score 170, first difference +0x08; baseline score 697 first difference +0x49: null area branch merges into first case epilogue instead of last, shifting jump table. Tried case breaks versus returns, default placement, rotated case ordering, goto and alternative null returns; floating comparison caused score improvement but altered initial frame and added comparison. Suspect compiler control-flow tail merging; original switch case bodies otherwise align.


class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCArea;
class CCParty {
public:
    CCArea* GetControlledArea();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ChunkManager {
public:
    int pad0[0x120 / 4];
};

class CCArea {
public:
    int pad0[0x658 / 4];
    ChunkManager* chunkManager;
};

class ScriptBackend {
public:
    CCArea* GetControlledArea();
};

class ScriptCommand {
public:
    int SETATMOSPHERE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00664A10
int ScriptCommand::SETATMOSPHERE(int, int)
{
    int mode;
    float value;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    CCParty* sb = g_clientExoApp->GetParty();
    CCArea* area = sb->GetControlledArea();
    if (area != 0) {
        ChunkManager* cm = area->chunkManager;
        unsigned char* atm = (unsigned char*)cm + 0x120;
        switch (mode) {
        case 0:
            *(float*)(atm + 0x28) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 1:
            *(float*)(atm + 0x2c) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 2:
            *(float*)(atm + 0x30) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 3:
            *(float*)(atm + 0x34) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 4:
            *(float*)(atm + 0x38) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 5:
            *(float*)(atm + 0x3c) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 6:
            *(float*)(atm + 0x40) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 7:
            *(float*)(atm + 0x44) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 9:
            *(float*)(atm + 0x48) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 10:
            *(float*)(atm + 0x50) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 11:
            *(float*)(atm + 0x68) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 12:
            *(float*)(atm + 0x6c) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 13:
            *(float*)(atm + 0x70) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 14:
            *(float*)(atm + 0x54) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 15:
            *(float*)(atm + 0x58) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 16:
            *(float*)(atm + 0x5c) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 17:
            *(float*)(atm + 0x60) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 18:
            *(float*)(atm + 0x64) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 22:
            *(float*)(atm + 0x4c) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 24:
            *(float*)(atm + 0x0c) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 25:
            *(float*)(atm + 0x10) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 26:
            *(float*)(atm + 0x14) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 27:
            *(float*)(atm + 0x74) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 28:
            *(float*)(atm + 0x78) = value; *(int*)(atm + 0x84) = 1;
            return 0;
        case 29:
            *(float*)(atm + 0x7c) = value; *(int*)(atm + 0x84) = 1;
            _ReadWriteBarrier();
            return 0;
        default: return -640;
        }
    }
    _ReadWriteBarrier();
    return 0;
}


