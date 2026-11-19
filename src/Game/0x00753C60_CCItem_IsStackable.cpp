class Stub {
public:
    char GetByte_0xC();
};

class CCItem {
public:
    int pad0[0x5D0 / 4];
    Stub defaultAmmo;
    int GetMaxStackSize();
    int IsStackable();
};

// FUNCTION: 0x00753C60
int CCItem::IsStackable()
{
    if (defaultAmmo.GetByte_0xC() == 0) {
        if (GetMaxStackSize() > 1)
            return 1;
    }
    return 0;
}
