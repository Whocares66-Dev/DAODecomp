struct ScaleformThing;
struct IndexResult { ScaleformThing* owner; unsigned index; };
struct ScaleformThing {
    int unk00; unsigned unk04;
    int FUN_00922E00(int value);
    IndexResult FUN_00924770(int value);
};
// Returns a bounded index in this range.
// FUNCTION: 0x00924770
IndexResult ScaleformThing::FUN_00924770(int value) {
    int index = FUN_00922E00(value);
    IndexResult result;
    result.owner = this;
    result.index = 0;
    if (index < 0) result.index = 0;
    else if ((unsigned)index >= unk04) result.index = unk04 - 1;
    else result.index = index;
    return result;
}
