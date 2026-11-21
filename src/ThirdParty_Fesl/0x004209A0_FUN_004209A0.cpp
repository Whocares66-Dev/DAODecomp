#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct UnnamedRecord {
    const char *unk0, *unk4;
    int unk8;
    bool FUN_00420780(const UnnamedRecord &other);
};
struct FUN_00424FC0_Type {
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
};
class FUN_00424FC0_Class {
public:
    int unk00, unk04, unk08, unk0C, unk10;
    int count;
    int pad18[(0x2e40 - 0x18) / 4];
    FUN_00424FC0_Type* FUN_004209A0(UnnamedRecord* value);
};
// Searches active records for a matching value.
// FUNCTION: 0x004209A0
FUN_00424FC0_Type* FUN_00424FC0_Class::FUN_004209A0(UnnamedRecord* value) {
    int i = 0;
    if (value) {
    int limit = count;
    FUN_00424FC0_Type* record = (FUN_00424FC0_Type*)((char*)this + 0x2e40);
    for (;;) {
        _ReadWriteBarrier();
        if (!value || i >= limit) break;
        if (*(char*)record && value->FUN_00420780(*(UnnamedRecord*)((char*)record + 4))) return record;
        ++i;
        record = (FUN_00424FC0_Type*)((char*)record + 0x2c);
    }
    }
    return 0;
}
