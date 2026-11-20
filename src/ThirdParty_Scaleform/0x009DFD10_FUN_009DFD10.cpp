#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class GFxGlyphRasterCache { public: class TextureEventHandler { public:
 int unk00,unk04,unk08,unk0C,unk10; float unk14,unk18; int unk1C,unk20,unk24,unk28,unk2C,unk30,unk34,unk38; int pad3C; int slots[32][5]; int tail[278]; static int vftable; TextureEventHandler(); }; };
struct ScaleformSettings00947160; ScaleformSettings00947160* __fastcall FUN_00947160(ScaleformSettings00947160*);
struct State9E1B70 { State9E1B70(); };
void* __fastcall FUN_009DC6F0(unsigned char*, float, float, float);
struct Stub9DEEE0 { Stub9DEEE0* FUN_009DEEE0(); };
// Initializes cache entries and related state.
// FUNCTION: 0x009DFD10
GFxGlyphRasterCache::TextureEventHandler::TextureEventHandler() {
 unk14=0.0f; unk18=0.0f; ((volatile int&)unk00)=0; unk04=0; unk08=0; unk0C=0; unk10=0; unk1C=0; unk20=0; unk24=0; unk28=0; _ReadWriteBarrier(); unk2C=0x40; unk30=0; unk34=0; unk38=0;
 int n=31; int* p = (int*)this + 18; do { p[-2]=(int)&vftable; p[-1]=0; p[0]=-1; p+=5; --n; } while(n>=0);
 int* q=(int*)this; q[0xaf]=0; q[0xb0]=0; q[0xb1]=0; q[0xb2]=0; q[0xb3]=0; q[0xb4]=0; q[0xb5]=0; q[0xb6]=0; q[0xb7]=0; q[0xb8]=0; _ReadWriteBarrier(); q[0xb9]=0; q[0xba]=0; q[0xbb]=0;
 FUN_00947160((ScaleformSettings00947160*)(q+0xbc)); ((State9E1B70*)(q+0xd0))->State9E1B70::State9E1B70(); FUN_009DC6F0((unsigned char*)(q+0xec), 0.5f,0.22222222f,0.05263158f);
 q[0x1ac]=0x400; q[0x1ad]=0; q[0x1ae]=0; q[0x1af]=0; q[0x1b0]=0; q[0x1b1]=0x40; q[0x1b2]=0; q[0x1b3]=0; q[0x1b4]=0; q[0x1b5]=0; q[0x1b6]=0x40; q[0x1b7]=0; q[0x1b8]=0; q[0x1b9]=0; q[0x1ba]=0; q[0x1bb]=0; q[0x1bc]=0; q[0x1bd]=0; q[0x1be]=0x40; q[0x1bf]=0; q[0x1c0]=0; q[0x1c1]=0; _ReadWriteBarrier(); q[0x1c2]=0; q[0x1c3]=0; q[0x1c4]=0;
 ((Stub9DEEE0*)(q+0x1cb))->FUN_009DEEE0(); for(int k=0;k<32;k++){ q[0xf+k*5]=0; q[0x13+k*5]=0; }
}


