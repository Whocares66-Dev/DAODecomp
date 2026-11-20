typedef struct {
    virtual void f0();
    virtual void f1();
    virtual int f2();
} Interface;

void* __fastcall FUN_0099AD70(Interface* object);
void __fastcall FUN_00983360(void* object);

// Sets the record at param_1+4 to the enclosing object's +0x18 value minus 0x4000 and its tag byte to 4; calls 0x983360 first when the tag is 5 or more.
// FUNCTION: 0x0097B4A0
void FUN_0097B4A0(char* param_1)
{
    unsigned char* pbVar1;
    char* iVar2;
    int edi;

    iVar2 = (char*)FUN_0099AD70(*(Interface**)(param_1 + 8));
    if (iVar2 == 0) {
        iVar2 = *(char**)(*(char**)(param_1 + 0x18) + 0x74);
    }
    pbVar1 = *(unsigned char**)(param_1 + 4);
    edi = *(int*)(iVar2 + 0x18);
    if (*pbVar1 >= 5) {
        FUN_00983360(pbVar1);
    }
    *(int*)(pbVar1 + 4) = edi - 0x4000;
    *pbVar1 = 4;
}
