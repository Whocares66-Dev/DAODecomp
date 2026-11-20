typedef struct {
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
} Query;
typedef struct {
    bool FUN_00966E00();
} Object;
// Walks linked objects until a flag is set or the chain ends.
// FUNCTION: 0x00966E00
bool Object::FUN_00966E00() {
    char* p = (char*)this;
    while (!p[0x39] && !p[0x38]) {
        char* child = *(char**)(p + 0x14);
        for (;;) {
            if (!child) return false;
            char* base = *(char**)(p + 0x14);
            if (((Query*)(base + 0x10))->vf08() == 11) break;
            child = *(char**)(child + 0x14);
        }
        p = child;
    }
    return true;
}
