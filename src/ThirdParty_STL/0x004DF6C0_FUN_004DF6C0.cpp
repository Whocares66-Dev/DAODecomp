struct Elem8 { int a, b; };
// Copies a range of eight-byte elements backward.
// FUNCTION: 0x004DF6C0
Elem8* FUN_004DF6C0(Elem8* first, Elem8* last, Elem8* dest)
{
    Elem8* out = dest - (last - first);
    if (first != last) {
        int offset = (char*)dest - (char*)last;
        do {
            --last;
            ((Elem8*)((char*)last + offset))->a = last->a;
            ((Elem8*)((char*)last + offset))->b = last->b;
        } while (last != first);
    }
    return out;
}
