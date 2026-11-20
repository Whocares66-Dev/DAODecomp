struct FeslArg { char FUN_00421B90(int, int); };
struct FeslObject { int unk0; int unk4; char FUN_00425C30(FeslArg*); };
// Increments the count when the operation succeeds.
// FUNCTION: 0x00425C30
char FeslObject::FUN_00425C30(FeslArg* p) {
    char result = p->FUN_00421B90(unk0, unk4);
    if (!result) return result;
    ++unk4;
    return 1;
}


