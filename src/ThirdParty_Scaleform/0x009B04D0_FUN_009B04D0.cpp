struct Entry { short unk0, unk2, unk4; unsigned short flags; };
unsigned __fastcall FUN_009AF320(unsigned* self);
void FUN_009B03A0(Entry* entries, unsigned count, void** values);

// Releases the selected storage resources and resets its length.
// FUNCTION: 0x009B04D0
void __fastcall FUN_009B04D0(unsigned* self)
{
    unsigned flags = *self;
    unsigned char gate = (unsigned char)(flags >> 30);
    if (gate & 1) {
        bool flag = ((flags >> 31) & 1) != 0;
        unsigned char* base = (unsigned char*)self + 0x1e;
        if (!flag) base = (unsigned char*)self + 0x2a;
        unsigned count = (flag & ~0x100) ? *((unsigned char*)self + 0x1c) : self[1];
        void** values = (void**)FUN_009AF320(self);
        FUN_009B03A0((Entry*)base, count, values);
        unsigned char sign = (unsigned char)(*self >> 31);
        if (sign & 1) {
            *((unsigned char*)self + 0x1c) = 0;
            return;
        }
        self[1] = 0;
    }
}
