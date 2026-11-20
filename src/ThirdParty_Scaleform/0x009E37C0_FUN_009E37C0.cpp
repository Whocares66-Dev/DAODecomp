// Candidate for 0x009E37C0 FUN_009E37C0. Check: python tools/daocheck.py <this file>
// Reads entry 10 (offset 0x28) of an object's vtable and returns it, without calling.

// FUNCTION: 0x009E37C0
int FUN_009E37C0(int* obj)
{
    return *(int*)(*obj + 0x28);
}
