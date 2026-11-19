// Candidate for 0x0062F7F0 Data::ReadFloatAtOffset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Data
{
    char pad0[8];
    char* base;
};

// FUNCTION: 0x0062F7F0
float __cdecl ReadFloatAtOffset(void* buffer, unsigned int offset)
{
    Data* d = (Data*)buffer;
    return *(float*)(d->base + offset);
}
