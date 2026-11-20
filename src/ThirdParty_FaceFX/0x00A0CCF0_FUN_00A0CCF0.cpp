struct FxName { int a, b; ~FxName(); };
namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
// FUNCTION: 0x00A0CCF0
void __fastcall FUN_00A0CCF0(FxName** param_1)
{
    FxName* p = param_1[0];
    FxName* end = p + reinterpret_cast<int*>(param_1)[2];
    while (p != end) {
        if (p != 0)
            p->~FxName();
        ++p;
    }
    OC3Ent::Face::FxFree(param_1[0], reinterpret_cast<int*>(param_1)[1] * 8);
    param_1[0] = 0;
    reinterpret_cast<int*>(param_1)[2] = 0;
    reinterpret_cast<int*>(param_1)[1] = 0;
}
