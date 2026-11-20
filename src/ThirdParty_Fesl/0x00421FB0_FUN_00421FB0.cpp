namespace Fesl {
struct FeslDateTime { virtual void vf00(); __forceinline FeslDateTime() {} };
}
// Initializes date and time fields and their embedded polymorphic object.
// FUNCTION: 0x00421FB0
void* __fastcall FUN_00421FB0(char* p) {
    *(volatile int*)(p+0x20)=0; *(volatile int*)(p+0x24)=0; *(volatile int*)(p+0x28)=0;
    ((volatile char*)p)[0x38]=1; ((volatile char*)p)[0x39]=1; *(short*)(p+0x3a)=0x7b2;
    ((Fesl::FeslDateTime*)(p+0x34))->Fesl::FeslDateTime::FeslDateTime();
    p[0x3c]=0; p[0x3d]=0; p[0x3e]=0; p[0]=0; *(int*)(p+0x30)=0; p[0x40]=0;
    return p;
}


