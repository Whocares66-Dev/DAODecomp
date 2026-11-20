void __fastcall FUN_00945E70(unsigned*);
void FUN_00946CF0();

// Advances the input position and processes the next item.
// FUNCTION: 0x00947120
void __fastcall FUN_00947120(unsigned* p) {
    if (p[6] < p[7]) {
        unsigned char* __restrict data = (unsigned char*)p[1];
        if ((*data & 7) == 0) {
            ++data;
            ++(volatile unsigned&)p[6];
            p[1] = (unsigned)data;
            FUN_00945E70(p);
            return;
        }
        FUN_00946CF0();
        ++(volatile unsigned&)p[6];
        FUN_00945E70(p);
    }
}


