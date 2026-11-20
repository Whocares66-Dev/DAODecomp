struct Word { unsigned char a,b,c,d; };
struct FUN_00922FC0_Object { int pad00; Word value; int pad08; unsigned flags; Word FUN_00922FC0(); };
// Returns the stored word if flag 0x10 is set, otherwise zero.
// FUNCTION: 0x00922FC0
Word FUN_00922FC0_Object::FUN_00922FC0() {
    volatile Word zero;
    Word* p;
    if (flags & 0x10) p = &value;
    else { zero.c = 0; zero.b = 0; zero.a = 0; zero.d = 0; p = (Word*)&zero; }
    return *p;
}
