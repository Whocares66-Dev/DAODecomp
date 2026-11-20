void FUN_00A1AB10(void*, void*);
namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }

// Clears the face buffer after releasing its allocated ranges.
// FUNCTION: 0x00A09450
void __fastcall FUN_00A09450(int* p)
{
    FUN_00A1AB10((void*)p[0], (char*)p[0] + p[2] * 16);
    OC3Ent::Face::FxFree((void*)p[0], (unsigned)(p[1] << 4));
    p[0] = 0;
    p[2] = 0;
    p[1] = 0;
}
