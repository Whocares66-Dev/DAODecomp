struct FeslStorage { char* begin; char* end; FeslStorage* FUN_0042A250(char*, char*); };
// Copies storage pairs backward across a range.
// FUNCTION: 0x00438B60
FeslStorage* FUN_00438B60(FeslStorage* first, FeslStorage* last, FeslStorage* dest) {
    if (last != first) {
        FeslStorage* d2 = (FeslStorage*)((char*)dest + 16);
        FeslStorage* s2 = (FeslStorage*)((char*)last + 16);
        do {
            last = (FeslStorage*)((char*)last - 32);
            dest = (FeslStorage*)((char*)dest - 32);
            s2 = (FeslStorage*)((char*)s2 - 32);
            d2 = (FeslStorage*)((char*)d2 - 32);
            if (last != dest) dest->FUN_0042A250(last->begin, *(char**)((char*)s2 - 12));
            if (s2 != d2) d2->FUN_0042A250(s2->begin, s2->end);
        } while (last != first);
    }
    return dest;
}


