namespace NXU {
struct SchemaStream {
    char pad[0x9f]; unsigned char flag;
    void readMem(void*, int);
    void FUN_008B71A0(unsigned char* param_1);
};
// FUNCTION: 0x008B71A0
void SchemaStream::FUN_008B71A0(unsigned char* param_1) {
    if (flag) {
        readMem(param_1 + 3, 1);
        readMem(param_1 + 2, 1);
        readMem(param_1 + 1, 1);
        readMem(param_1, 1);
    } else {
        readMem(param_1, 4);
    }
}
}
