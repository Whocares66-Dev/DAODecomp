struct Buffer { char data[0x440]; char* Copy(const char* source); };
char* __cdecl strncpy(char* dst, const char* src, unsigned int count);
struct FUN_004322F0_Object {
    int unk0; int unk4; Buffer buffer; char unk448; char unk449; char unk44A[0x10];
    FUN_004322F0_Object* FUN_004322F0(char* arg1, int arg2, int arg3, char* arg4);
};
// FUNCTION: 0x004322F0
FUN_004322F0_Object* FUN_004322F0_Object::FUN_004322F0(char* arg1, int arg2, int arg3, char* arg4) {
    unk0 = arg2; unk4 = arg3;
    char* p = buffer.data; p[0] = 0; p[0x400] = 0;
    unk448 = 0; unk449 = 0;
    if (arg4) buffer.Copy(arg4);
    char* dst = unk44A;
    *dst = 0;
    if (!arg1) { *dst = (char)arg1; return this; }
    strncpy(dst, arg1, 0x10);
    return this;
}
