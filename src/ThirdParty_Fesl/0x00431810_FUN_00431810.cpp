// Follows an object pointer at +4 and returns its field at +0x130, or null.
// FUNCTION: 0x00431810
unsigned int __fastcall FUN_00431810(void* param_1) {
    void* value = *(void**)((char*)param_1 + 4);
    if (value == 0) return 0;
    return *(unsigned int*)((char*)value + 0x130);
}
