// FUNCTION: 0x00431A10
int __fastcall FUN_00431A10(void* param)
{
    int value = *(int*)((char*)param + 4);
    if (value != 0) {
        value = *(int*)((char*)value + 0x7c);
        value += 0x10;
        if (value != 0)
            return value + 0x44a;
    }
    return 0;
}
