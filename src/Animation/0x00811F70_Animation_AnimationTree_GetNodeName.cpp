// Candidate for 0x00811F70 Animation::AnimationTree::GetNodeName.

namespace Animation {
class AnimationTree {
public:
    void* GetNodeName(unsigned int index);
private:
    char pad0[0x10];
    int unk10;
    int unk14;
    int* unk18;
};
}

// FUNCTION: 0x00811F70
void* Animation::AnimationTree::GetNodeName(unsigned int index)
{
    int value = unk18[index * 7];
    if (value == -1) {
        return 0;
    }
    return (char*)unk10 + 4 + value;
}
