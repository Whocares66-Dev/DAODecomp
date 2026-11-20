#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GFxStream {
public:
 int unk4, unk8, unkC; int* unk10; int unk14; LONG* unk18; int unk1C[5]; int unk30, unk34, unk38; int* unk3C;
 virtual ~GFxStream() throw();
 void FUN_00915BA0(int, int, int) throw();
 GFxStream(int*, int, int);
};
int** __fastcall FUN_0090F280(int**) throw();
// Initializes the stream and its internal buffer.
// FUNCTION: 0x00915EA0
GFxStream::GFxStream(int* a, int b, int c) {
 _ReadWriteBarrier();
 unk10 = 0;
 FUN_0090F280((int**)&unk18);
 unk34 = (int)&unk3C;
 unk38 = 0x200;
 FUN_00915BA0((int)a, b, c);
}



