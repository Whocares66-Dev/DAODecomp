namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct Holder { int pad[12]; float* unk30; void FUN_009100F0(float* p); };

// Copies rectangle origin and computes its dimensions, allocating storage if needed.
// FUNCTION: 0x009100F0
void Holder::FUN_009100F0(float* p) {
    if (!unk30) unk30 = (float*)GMemory::Alloc(0x10);
    float* dst = unk30;
    dst[0] = p[0];
    dst[1] = p[1];
    dst[2] = p[2] - p[0];
    dst[3] = p[3] - p[1];
}
