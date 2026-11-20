struct IndexRange;
struct IndexResult { IndexRange* owner; unsigned index; };
struct IndexRange {
    int unk00; unsigned unk04;
    int FUN_00986170(int value);
    IndexResult FUN_00986DF0(int value);
};
// Returns a bounded index in this range.
// FUNCTION: 0x00986DF0
IndexResult IndexRange::FUN_00986DF0(int value) {
    int index = FUN_00986170(value);
    IndexResult result;
    result.owner = this;
    result.index = 0;
    if (index < 0) result.index = 0;
    else if ((unsigned)index >= unk04) result.index = unk04 - 1;
    else result.index = index;
    return result;
}


