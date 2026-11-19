// Candidate for 0x008910E0 InputBinding::FirstKey. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputBinding {
public:
    int unk0;
    int* FirstKey(int* out);
};

// FUNCTION: 0x008910E0
int* InputBinding::FirstKey(int* out)
{
    *out = unk0;
    return out;
}
