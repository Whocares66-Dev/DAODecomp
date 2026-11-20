struct GFxResource
{
    int pad0[4];
    void FUN_0094A830(float value, int arg, float scale);
};

class GFxShapeCharacterDef
{
public:
    char pad0[0x10];
    GFxResource resource;
    void vfunction11(float value, int arg);
};

// FUNCTION: 0x0094C4C0
void GFxShapeCharacterDef::vfunction11(float value, int arg)
{
    resource.FUN_0094A830(value, arg, 100.0f);
}
