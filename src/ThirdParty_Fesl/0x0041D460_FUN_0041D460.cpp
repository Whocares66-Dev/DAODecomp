// Checks whether either object field is present.
// FUNCTION: 0x0041D460
int __fastcall FUN_0041D460(void* self)
{
    if (*(int*)((char*)self + 0x20) == 0 && *(int*)((char*)self + 0x28) == 0)
        return 0;
    return 1;
}
