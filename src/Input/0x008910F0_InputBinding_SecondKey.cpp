// Candidate for 0x008910F0 InputBinding::SecondKey. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputBinding {
public:
    int unk0;
    int unk4;
    int* SecondKey(int* out);
};

// FUNCTION: 0x008910F0
int* InputBinding::SecondKey(int* out)
{
    *out = unk4;
    return out;
}
