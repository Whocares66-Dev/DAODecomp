namespace std {
template <class T>
struct vector {
    void VectorReserveIfLarger(unsigned int n);
    void push_back(const T& v);
};
}

namespace Core {
}

namespace Animation {
class AnimationTree {
public:
    void* GetNodeName(unsigned int index);
    void* GetNodeClipName(unsigned int index);
    unsigned char GetNodesWithClips(std::vector<unsigned int>& outVector);
private:
    char pad0[0x10];
    int unk10;
    int unk14;
    int* unk18;
    unsigned int unk1C;
};
}

// FUNCTION: 0x00812880
unsigned char Animation::AnimationTree::GetNodesWithClips(std::vector<unsigned int>& outVector)
{
    unsigned int i;
    unsigned int n = unk1C;
    if (n > 0) {
        outVector.VectorReserveIfLarger(n);
    }
    i = 0;
    if (unk1C > 0) {
        do {
            void* clip = GetNodeClipName(i);
            if (clip != 0) {
                unsigned int name = (unsigned int)GetNodeName(i);
                outVector.push_back(name);
            }
            i = i + 1;
        } while (i < unk1C);
    }
    return 1;
}
