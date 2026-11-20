void FUN_00A15960(void*, void*);
namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }

// Clears the face buffer after releasing its allocated ranges.
// FUNCTION: 0x00A15EE0
void __fastcall FUN_00A15EE0(int* p)
{
    FUN_00A15960((void*)p[0], (char*)p[0] + p[2] * 16);
    OC3Ent::Face::FxFree((void*)p[0], (unsigned)(p[1] << 4));
    p[0] = 0;
    p[2] = 0;
    p[1] = 0;
}
