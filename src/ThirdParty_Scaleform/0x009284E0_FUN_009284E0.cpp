class GFxObj {
public:
    int pad0[8];
    unsigned int* field_0x20;
    unsigned int* FUN_009284E0();
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }

// Lazily allocates and returns the zeroed 12-byte state at +0x20.
// FUNCTION: 0x009284E0
unsigned int* GFxObj::FUN_009284E0() {
    if (field_0x20 == 0) {
        unsigned int* p = (unsigned int*)GMemory::Alloc(12);
        if (p != 0) {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0;
        } else {
            p = 0;
        }
        field_0x20 = p;
    }
    return field_0x20;
}
