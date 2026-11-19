// Candidate for 0x00811FA0 Animation::AnimationTree::GetNodeClipName.

namespace Animation {
class AnimationTree {
public:
    void* GetNodeClipName(unsigned int index);
private:
    char pad0[0x10];
    int unk10;
    int unk14;
    int* unk18;
};
}

// FUNCTION: 0x00811FA0
void* Animation::AnimationTree::GetNodeClipName(unsigned int index)
{
    int value = unk18[index * 7 + 1];
    if (value == -1) {
        return 0;
    }
    return (char*)unk10 + 4 + value;
}
