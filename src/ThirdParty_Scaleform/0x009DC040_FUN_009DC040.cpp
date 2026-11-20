struct FUN_009DC040_Arg { int unk0; int unk4; };
void FUN_009DBE70(FUN_009DC040_Arg*, int, int, int);

// Forwards three values and the object's +4 field to FUN_009DBE70.
// FUNCTION: 0x009DC040
void FUN_009DC040(FUN_009DC040_Arg* a, int b, int c)
{
    FUN_009DBE70(a, a->unk4, b, c);
}
