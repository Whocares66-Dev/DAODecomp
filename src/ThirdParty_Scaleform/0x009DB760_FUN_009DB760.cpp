// Candidate for 0x009DB760 FUN_009DB760. Check: python tools/daocheck.py <this file>

// FUNCTION: 0x009DB760
void __fastcall FUN_009DB760(void* param)
{
    *(int*)((char*)param + 0x1c) = 0;
    *((char*)param + 0x8d) = 0;
}
