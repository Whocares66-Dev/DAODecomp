#include "Fesl/FeslUnknown_00420960.h"
#include <intrin.h>
#include <string.h>

extern Fesl::FeslUnknown_00420780 DAT_00BF17C8;
extern Fesl::FeslUnknown_00420780 DAT_00BF172C;
extern Fesl::FeslUnknown_00420780 DAT_00BF1738;
extern Fesl::FeslUnknown_00420780 DAT_00BF1744;

namespace Fesl
{

// FUNCTION: 0x00420780
bool FeslUnknown_00420780::FUN_00420780(const FeslUnknown_00420780 &other)
{
    if (strcmp(name, other.name) != 0)
        return false;
    if (id)
        return id == other.id;
    return strcmp(qualifier, other.qualifier) == 0;
}

// FUNCTION: 0x00420960
FeslUnknown_00420960::Slot *FeslUnknown_00420960::FUN_00420960()
{
    for (int i = 0; i < 0x20; ++i)
    {
        if (!slots[i].used)
        {
            slots[i].used = true;
            if (i + 1 > count)
                count = i + 1;
            return &slots[i];
        }
    }
    return 0;
}

// FUNCTION: 0x004209A0
FeslUnknown_00420960::Slot *FeslUnknown_00420960::FUN_004209A0(FeslUnknown_00420780 *value)
{
    int i = 0;
    if (value)
    {
        int limit = count;
        Slot *record = slots;
        for (;;)
        {
            _ReadWriteBarrier();
            if (!value || i >= limit)
                break;
            if (record->used && value->FUN_00420780(record->key))
                return record;
            ++i;
            ++record;
        }
    }
    return 0;
}

// FUNCTION: 0x00424A80
FeslUnknown_00420960::Slot *FeslUnknown_00420960::FUN_00424A80(const char *name)
{
    if (!strcmp(name, DAT_00BF17C8.qualifier))
        return FUN_004209A0(&DAT_00BF17C8);
    if (!strcmp(name, DAT_00BF172C.qualifier))
        return FUN_004209A0(&DAT_00BF172C);
    if (!strcmp(name, DAT_00BF1738.qualifier))
        return FUN_004209A0(&DAT_00BF1738);
    if (!strcmp(name, DAT_00BF1744.qualifier))
        return FUN_004209A0(&DAT_00BF1744);
    return 0;
}

// FUNCTION: 0x00424FC0
void FeslUnknown_00420960::FUN_00424FC0(FeslUnknown_00420780 *key, const int *data, int value)
{
    Slot *slot = FUN_004209A0(key);
    if (!slot)
        slot = FUN_00420960();
    slot->key = *key;
    slot->unk10[0] = data[0];
    slot->unk10[1] = data[1];
    slot->unk10[2] = data[2];
    slot->unk10[3] = data[3];
    slot->unk10[4] = data[4];
    slot->unk10[5] = data[5];
    slot->unk10[6] = value;
}

} // namespace Fesl
