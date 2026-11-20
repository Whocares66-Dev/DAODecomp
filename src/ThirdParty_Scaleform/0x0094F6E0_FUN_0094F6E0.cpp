// Candidate for 0x0094F6E0 FUN_0094F6E0.
// mov ecx,[ecx+0x30]; xor eax,eax; cmp ecx,1; sete al; ret  -> returns (this->unk30 == 1)
// The compiler barrier keeps the field load in its own register instead of folding it into cmp.
#include <intrin.h>

// FUNCTION: 0x0094F6E0
bool __fastcall FUN_0094F6E0(int self)
{
    int v = *(int*)(self + 0x30);
    _ReadWriteBarrier();
    return v == 1;
}
