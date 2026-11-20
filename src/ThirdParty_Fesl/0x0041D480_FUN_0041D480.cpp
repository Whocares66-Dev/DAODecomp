// Checks whether either object field is present.
// FUNCTION: 0x0041D480
int __fastcall FUN_0041D460(void* self)
{
    if (*(int*)((char*)self + 0x8) == 0 && *(int*)((char*)self + 0x10) == 0)
        return 0;
    return 1;
}
