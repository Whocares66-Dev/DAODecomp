namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GFxConstShapeWithStyles { public: int pad00[13]; int* field_0x34; int* vfunction10(); };
// Allocates and initializes the three-word field on demand.
// FUNCTION: 0x0094CBD0
int* GFxConstShapeWithStyles::vfunction10() {
    if (!field_0x34) {
        int* p = (int*)GMemory::Alloc(12);
        if (p) { p[0]=0; p[1]=0; p[2]=0; }
        else p = 0;
        field_0x34 = p;
    }
    return field_0x34;
}
