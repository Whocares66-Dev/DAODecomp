// Candidate for 0x0096BE20 FUN_0096BE20. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Forwards three arguments to the resource at this+0x14, with the resource's address first.
void FUN_0091A770(void* resource, int a, int b, int c);

class GFxSpriteDef {
public:
    char pad0[0x14];
    int GFxResource_data;
    void FUN_0096BE20(int a, int b, int c);
};

// FUNCTION: 0x0096BE20
void GFxSpriteDef::FUN_0096BE20(int a, int b, int c)
{
    FUN_0091A770(&GFxResource_data, a, b, c);
}
