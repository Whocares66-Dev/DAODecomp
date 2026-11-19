namespace std {
template<class T> class vector {
public:
    void VectorReserveIfLarger(unsigned int n);
    void push_back(const T& v);
};
}

namespace Animation {
class AnimationTree {
public:
    void* GetNodeClipName(unsigned int index);
    bool GetClipNames(std::vector<unsigned int>* outVector);
private:
    char pad0[0x10];
    int unk10;
    int unk14;
    int* unk18;
    unsigned int unk1C;
};
}

// FUNCTION: 0x00812830
bool Animation::AnimationTree::GetClipNames(std::vector<unsigned int>* outVector)
{
    outVector->VectorReserveIfLarger(unk1C);
    unsigned int index = 0;
    if (unk1C > index) {
        do {
            void* name = GetNodeClipName(index);
            if (name != 0) {
                outVector->push_back(*(unsigned int*)&name);
            }
            index = index + 1;
        } while (index < unk1C);
    }
    return true;
}
