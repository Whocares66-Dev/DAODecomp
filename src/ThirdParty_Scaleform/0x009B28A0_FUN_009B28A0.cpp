struct DataInit { char data[0x64]; DataInit(); };
void* __fastcall FUN_009CED80(void*);
// Initializes a Scaleform data structure and its embedded blocks.
// FUNCTION: 0x009B28A0
void* __fastcall FUN_009B28A0(char* p, void*) {
    *(int*)(p+0)=0; *(int*)(p+4)=0; *(int*)(p+8)=0;
    ((DataInit*)(p+0x14))->DataInit::DataInit();
    *(int*)(p+0x78)=0; *(short*)(p+0x7c)=0;
    p[0x7e]=0; p[0x7f]=0; p[0x80]=0; p[0x81]=0; p[0x82]=0; p[0x83]=0;
    *(int*)(p+0x84)=0; *(short*)(p+0x88)=0;
    p[0x8a]=0; p[0x8b]=0; p[0x8c]=0; p[0x8d]=0; p[0x8e]=0; p[0x8f]=0;
    *(volatile int*)(p+0x90)=0; *(short*)(p+0x94)=0; *(short*)(p+0x96)=0;
    FUN_009CED80(p+0x98);
    *(volatile int*)(p+0xc4)=0; *(volatile int*)(p+0x9c)=-1;
    *(volatile float*)(p+0x18)=0.0f; *(volatile float*)(p+0x1c)=0.0f;
    float f=0.0f; f+=f;
    *(volatile float*)(p+0x20)=f; *(volatile float*)(p+0x24)=f;
    *(volatile int*)(p+0xc8)=-1; *(volatile int*)(p+0xc)=0; *(volatile int*)(p+0x10)=0;
    return p;
}
