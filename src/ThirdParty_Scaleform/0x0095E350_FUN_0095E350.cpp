// Candidate for 0x0095E350 FUN_0095E350. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GFxFont {
public:
    void FUN_0090F2A0(const char* text);
    void* vfunction17(void* value);
};
extern const char DAT_00ADFF52[];

// FUNCTION: 0x0095E350
void* GFxFont::vfunction17(void* value)
{
    ((GFxFont*)value)->FUN_0090F2A0(DAT_00ADFF52);
    return value;
}
