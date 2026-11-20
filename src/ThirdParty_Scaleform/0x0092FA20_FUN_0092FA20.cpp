// Returns whether the byte at this is 8 or 11 (a Scaleform tag byte check).
class GFxTagByte {
public:
    char tag;
    int IsTag8Or11() const;
};

// FUNCTION: 0x0092FA20
int GFxTagByte::IsTag8Or11() const {
    if (tag != 8 && tag != 11) {
        return 0;
    }
    return 1;
}
