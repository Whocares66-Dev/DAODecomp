struct ContainerAt28 { int* items; int unk4; unsigned count; };
struct FaceFXObject {
    char pad0[0x28];
    ContainerAt28* entries;
    unsigned Find(int value);
};
// FUNCTION: 0x00A0E220
unsigned FaceFXObject::Find(int value) {
    unsigned count = entries->count;
    unsigned i = 0;
    if (count > 0) {
        int* p = entries->items;
        do {
            if (value == *p) return i;
            ++i;
            ++p;
        } while (i < count);
    }
    return 0xffffffff;
}
