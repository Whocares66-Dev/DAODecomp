typedef struct { int unk[28]; } FeslValue;
extern int (__cdecl *DAT_00BF1E0C)(const FeslValue*, const FeslValue*);
// Compares two values using the registered comparator.
// FUNCTION: 0x00437BB0
char __cdecl FUN_00437BB0(FeslValue a, FeslValue b)
{
    return DAT_00BF1E0C(&a, &b) < 0;
}
