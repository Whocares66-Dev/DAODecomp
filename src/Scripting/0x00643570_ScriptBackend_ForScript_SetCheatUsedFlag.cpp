namespace Gff4 {
class BlockRef {
public:
    int unk0;
    int unk4;
    int unk8;
    bool HasField(unsigned int id);
    void SetUInt8(unsigned int fieldId, void* value);
};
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
    if (ref.unk0 != 0) {
        int v = EngineServices::GetBuildVersion();
        ((Stub*)v)->GetDword_0x0();
        if (ref.HasField(0x3e87)) {
            flag = 1;
            ref.SetUInt8(0x3e87, &flag);
        }
    }
}
