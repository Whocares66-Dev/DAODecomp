struct WrappedResourceKey;
class GFxSystemFontResourceKeyInterface {
public:
    unsigned char vfunction6(WrappedResourceKey* param1, int* param2);
};
struct WrappedResourceKey { int pad; int FUN_0095EAF0(int value); };

// FUNCTION: 0x0095EBB0
unsigned char GFxSystemFontResourceKeyInterface::vfunction6(WrappedResourceKey* param1, int* param2) {
    if (this != (GFxSystemFontResourceKeyInterface*)*param2)
        return false;
    return param1->FUN_0095EAF0(param2[1]);
}
