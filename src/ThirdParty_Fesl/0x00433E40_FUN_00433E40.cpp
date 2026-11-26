// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

struct FeslArray_00433E40 {
    int** begin;
    int** end;
};

struct FeslUnknown_00433E40 {
    int unk00;
    FeslArray_00433E40* array;

    int FUN_00433E40();
};

// Returns element count (end - begin) of pointer array at +0x04 when non-null, else 0.
// FUNCTION: 0x00433E40
int FeslUnknown_00433E40::FUN_00433E40() {
    FeslArray_00433E40* a = array;
    if (a != 0) {
        return (int)(a->end - a->begin);
    }
    return 0;
}
