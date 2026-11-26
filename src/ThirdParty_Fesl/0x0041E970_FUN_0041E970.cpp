// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

class FeslServerInfo_E970 {
public:
    char pad0[0x110];
    bool sslDisabled;

    bool FUN_0041E970() const;
};

// Returns the SSL-disabled flag at +0x110 (vftable 0x00AE3368 slot 18; pairs with setter 0x0041E960 and dump 0x0041E980).
// FUNCTION: 0x0041E970
bool FeslServerInfo_E970::FUN_0041E970() const
{
    return sslDisabled;
}
