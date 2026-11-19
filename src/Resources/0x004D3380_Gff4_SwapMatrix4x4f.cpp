// Candidate for 0x004D3380 Gff4::SwapMatrix4x4f. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Endian {
void SwapUInt32Array(void* data, unsigned int count);
}

namespace Gff4 {
// FUNCTION: 0x004D3380
void __fastcall SwapMatrix4x4f(void* data)
{
    Endian::SwapUInt32Array(data, 0x10);
}
}
