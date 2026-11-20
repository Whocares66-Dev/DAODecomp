// FUNCTION: 0x00920A40
int __fastcall FUN_00920A40(void* self)
{
    int* p = *(int**)((char*)self + 0xCC);
    if (p != 0 && *p != 0)
        return 1;
    return 0;
}
