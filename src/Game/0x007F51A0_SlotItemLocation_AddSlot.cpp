namespace std {
template <class K, class V> struct map {
    int* find(unsigned int* out, const unsigned int* key);
    int FUN_004DB640(unsigned int* hint, unsigned int* key);
    char pad0[4];
    int unk4;
    char pad8[0xc];
};
}

int __cdecl _invalid_parameter_noinfo();

class SlotItemLocation {
public:
    int AddSlot(unsigned int slot);
    char pad0[8];
    std::map<unsigned int, void*> slots;
};

// FUNCTION: 0x007F51A0
int SlotItemLocation::AddSlot(unsigned int slot)
{
    unsigned int local_14[5];
    int iVar1 = ((int*)this)[3];
    int* piVar2 = slots.find(local_14, &slot);
    int puVar3 = *piVar2;
    if (puVar3 == 0 || puVar3 != (int)&slots) {
        puVar3 = _invalid_parameter_noinfo();
    }
    if (piVar2[1] == iVar1) {
        local_14[0] = slot;
        local_14[1] = 0;
        puVar3 = slots.FUN_004DB640(local_14 + 2, local_14);
    }
    return puVar3;
}
