// Virtual slot 6 of GFxGradientImageResourceKey: when the pair's key is this key, asks param_1 about the pair's value.

class GFxGradientImageResourceKey;

struct GFxGradientImageResourceKeyPair {
    GFxGradientImageResourceKey* key;
    int value;
};

class GFxGradientImageResourceValue {
public:
    bool FUN_009CECB0(int value);
};

class GFxGradientImageResourceKey {
public:
    virtual bool vfunction6(GFxGradientImageResourceValue* other, GFxGradientImageResourceKeyPair* pair);
};

// FUNCTION: 0x009CED60
bool GFxGradientImageResourceKey::vfunction6(GFxGradientImageResourceValue* other, GFxGradientImageResourceKeyPair* pair)
{
    if (this != pair->key) {
        return false;
    }
    return other->FUN_009CECB0(pair->value);
}
