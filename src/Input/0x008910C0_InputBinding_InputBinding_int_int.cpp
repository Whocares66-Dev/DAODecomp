// Candidate for 0x008910C0 InputBinding::InputBinding(int,int).

class InputBinding {
public:
    int unk0;
    int unk4;
    unsigned char unk8;
    unsigned char unk9;
    InputBinding(int key1, int key2);
};

// FUNCTION: 0x008910C0
InputBinding::InputBinding(int key1, int key2)
{
    unk0 = key1;
    unk4 = key2;
    unk8 = 1;
    unk9 = 1;
}
