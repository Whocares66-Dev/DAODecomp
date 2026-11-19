class CCPlaceable {
public:
    int pad0[0x638 / 4];
    unsigned char baseType;
    int BlocksSight();
};

// FUNCTION: 0x0067A670
int CCPlaceable::BlocksSight()
{
    if (baseType != 1 && baseType != 8)
        return 0;
    return 1;
}
