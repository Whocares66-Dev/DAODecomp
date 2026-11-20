struct Container {
    int unk0; int unk4;
    void FUN_009B00E0(void* local, int param);
};
struct Returned { Container* object; int unk4; int index; int pad[2]; };
struct ScaleformObject {
    char pad0[0x2c]; Container container;
    bool ProcessFlags(); int GetIndex(int value);
};
// FUNCTION: 0x00996DC0
int ScaleformObject::GetIndex(int value) {
    Returned local;
    ProcessFlags();
    container.FUN_009B00E0(&local, value);
    int result;
    if (local.object == 0) result = -1;
    else {
        result = local.index;
        if ((unsigned)result >= (unsigned)local.object->unk4) result = -1;
    }
    if (result < 0) result = -1;
    return result;
}
