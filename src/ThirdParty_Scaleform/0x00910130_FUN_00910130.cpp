// Candidate for 0x00910130 FUN_00910130. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct Holder { int pad[11]; float* rect; void FUN_00910130(float* p); };

// FUNCTION: 0x00910130
void Holder::FUN_00910130(float* p) {
    if (!rect) rect = (float*)GMemory::Alloc(0x10);
    float* dst = rect;
    dst[0] = p[0];
    dst[1] = p[1];
    dst[2] = p[2] - p[0];
    dst[3] = p[3] - p[1];
}
