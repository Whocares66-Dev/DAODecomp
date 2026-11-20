struct FUN_00438690_Obj {
    int data[8];
    FUN_00438690_Obj* FUN_00438690(int* param);
};

struct FUN_0043B260_Obj {
    FUN_00438690_Obj* begin;
    FUN_00438690_Obj* end;
    FUN_00438690_Obj* capacity;
    void FUN_0043ac60(FUN_00438690_Obj* pos, int* param);
    FUN_00438690_Obj* FUN_0043B260(FUN_00438690_Obj* pos, int* param);
};

// FUNCTION: 0x0043B260
FUN_00438690_Obj* FUN_0043B260_Obj::FUN_0043B260(FUN_00438690_Obj* pos, int* param)
{
    int index = ((int)pos - (int)begin) >> 5;
    if (end == capacity || pos != end) {
        FUN_0043ac60(pos, param);
    } else {
        FUN_00438690_Obj* oldEnd = end;
        end = (FUN_00438690_Obj*)((char*)oldEnd + 0x20);
        if (oldEnd != 0)
            oldEnd->FUN_00438690(param);
    }
    return (FUN_00438690_Obj*)((char*)begin + index * 0x20);
}
