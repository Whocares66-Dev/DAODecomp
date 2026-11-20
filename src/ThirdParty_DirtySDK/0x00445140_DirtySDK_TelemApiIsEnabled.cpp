namespace DirtySDK {
// FUNCTION: 0x00445140
int __fastcall TelemApiIsEnabled(void* param) {
    unsigned char* bytes = (unsigned char*)param;
    if ((bytes[0x678] & 4) != 0 || *(int*)((char*)param + 0x49c) == 1 || *(int*)((char*)param + 0x4a0) == 1) return 0;
    return 1;
}
}
