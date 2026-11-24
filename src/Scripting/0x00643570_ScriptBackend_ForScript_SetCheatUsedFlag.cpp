#include "Gff4/BlockRef.h"
namespace Gff4 {
}

class SaveGame {
public:
    void GetVersionStruct(void* outHandle);
};

class EngineServices {
public:
    static int GetBuildVersion();
};

class Stub {
public:
    void GetDword_0x0();
};

class ScriptBackend {
public:
    static void __fastcall ForScript_SetCheatUsedFlag(SaveGame* save);
};

// FUNCTION: 0x00643570
void __fastcall ScriptBackend::ForScript_SetCheatUsedFlag(SaveGame* save)
{
    unsigned char flag;
    Gff4::BlockRef ref;
    save->GetVersionStruct(&ref);
    if (ref.block != 0) {
        int v = EngineServices::GetBuildVersion();
        ((Stub*)v)->GetDword_0x0();
        if (ref.HasField(0x3e87)) {
            flag = 1;
            ref.SetUInt8(0x3e87, &flag);
        }
    }
}
