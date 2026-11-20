// Tests bit 0x01 at +0x2A and requires the dword at +0x20 to be zero.
// FUNCTION: 0x009AC2F0
int __fastcall FUN_009AC2F0(void* p, void*)
{
    return ((*(unsigned char*)((char*)p + 0x2A) & 1) != 0) && (*(int*)((char*)p + 0x20) == 0);
}
