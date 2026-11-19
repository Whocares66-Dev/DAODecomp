// Candidate for 0x0069F670 CommandParameterBlock::CommandParameterBlock.

namespace std {
struct wstring {
    wstring();
};
}

class CommandParameterBlock {
public:
    CommandParameterBlock();
    int unk0;
    int unk4;
    int unk8;
    float unkC;
    std::wstring name;
};

// FUNCTION: 0x0069F670
CommandParameterBlock::CommandParameterBlock()
{
    unkC = 1.0f;
    unk0 = 0;
    unk4 = 0;
    unk8 = 1;
}
