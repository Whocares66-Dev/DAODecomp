// Initializes fixed-point bounds and scalar state.
// FUNCTION: 0x009D5830
void __fastcall FUN_009D5830(void* p)
{
    *(float*)((char*)p + 0x3c) = 1.0f;
    *(int*)((char*)p + 8) = 0;
    *(float*)((char*)p + 0x40) = 1.0f;
    *(int*)((char*)p + 0x1c) = 0;
    *(int*)((char*)p + 0x30) = 0;
    *(float*)((char*)p + 0x44) = 0.0f;
    *(int*)((char*)p + 0x34) = 0x7fffffff;
    *(float*)((char*)p + 0x48) = 0.0f;
    *(int*)((char*)p + 0x38) = (int)0x80000001;
}
