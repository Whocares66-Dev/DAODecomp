class GFxShapeWithStyles {
public:
    int pad0[19];
    unsigned int* field_0x4C;
    unsigned int* vfunction10();
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }

// FUNCTION: 0x0094CEF0
unsigned int* GFxShapeWithStyles::vfunction10() {
    if (field_0x4C == 0) {
        unsigned int* p = (unsigned int*)GMemory::Alloc(12);
        if (p != 0) {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0;
        } else {
            p = 0;
        }
        field_0x4C = p;
    }
    return field_0x4C;
}
