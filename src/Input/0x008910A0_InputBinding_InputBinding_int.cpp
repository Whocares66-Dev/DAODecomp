// Candidate for 0x008910A0 InputBinding::InputBinding(int). Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputBinding {
public:
    int unk0;
    int unk4;
    unsigned char unk8;
    unsigned char unk9;
    InputBinding(int key);
};

// FUNCTION: 0x008910A0
InputBinding::InputBinding(int key)
{
    unk0 = key;
    unk4 = 0;
    unk8 = 1;
    unk9 = 0;
}
