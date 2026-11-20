class GFxPlaceObject2 {
public:
    char pad0[0xC];
    int field_0xC;
    void FUN_0094D950(int* field, int* param, int mode);
    void vfunction2(int* param);
};

// FUNCTION: 0x00956260
void GFxPlaceObject2::vfunction2(int* param)
{
    FUN_0094D950(&field_0xC, param, -1);
}
