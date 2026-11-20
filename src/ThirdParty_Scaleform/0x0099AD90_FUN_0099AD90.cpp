typedef struct {
    virtual void unk00();
    virtual void unk04();
    virtual unsigned unk08();
} Interface;

// Returns the enclosing object when the virtual type is in the supported range.
// FUNCTION: 0x0099AD90
void* __fastcall FUN_0099AD90(Interface* p) {
    switch (p->unk08()) { case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34:
        return (char*)p - 16; }
    return 0;
}


