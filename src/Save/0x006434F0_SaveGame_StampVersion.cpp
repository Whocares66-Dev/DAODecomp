namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt8(unsigned int fieldId, void* value);
    bool HasField(unsigned int id);
};
}

namespace EngineServices {
int __cdecl GetBuildVersion();
}

class Stub {
public:
    int GetDword_0x0();
};

class SaveGame {
public:
    void GetVersionStruct(void* outHandle);
    void StampVersion();
    char pad0[0x10];
};

// FUNCTION: 0x006434F0
void SaveGame::StampVersion()
{
    int local_c[3];
    int local_10;
    unsigned char local_11;

    GetVersionStruct(local_c);
    if (local_c[0] != 0) {
        int v = EngineServices::GetBuildVersion();
        local_10 = ((Stub*)v)->GetDword_0x0();
        ((Gff4::BlockRef*)local_c)->SetInt32(0x4182, &local_10);
        local_10 = 1;
        ((Gff4::BlockRef*)local_c)->SetInt32(0x4183, &local_10);
        bool bVar1 = ((Gff4::BlockRef*)local_c)->HasField(0x3e87);
        if (bVar1) {
            local_11 = 0;
            ((Gff4::BlockRef*)local_c)->SetUInt8(0x3e87, &local_11);
        }
    }
}
