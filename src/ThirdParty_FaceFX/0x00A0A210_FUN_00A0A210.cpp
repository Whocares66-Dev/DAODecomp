extern int* DAT_00C4BD40;
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }

// FUNCTION: 0x00A0A210
void FUN_00A0A210()
{
    if (DAT_00C4BD40 == 0) {
        int* p = (int*)OC3Ent::Face::FxAlloc(8);
        DAT_00C4BD40 = p;
        if (p != 0) {
            p[0] = 0;
            p[1] = 0;
        }
    }
}
