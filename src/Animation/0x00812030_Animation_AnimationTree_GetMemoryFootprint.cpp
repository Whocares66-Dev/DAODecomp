// Candidate for 0x00812030 Animation::AnimationTree::GetMemoryFootprint.

class Resources {
public:
    int Size();
};

namespace Animation {
class AnimationTree {
public:
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
private:
    char pad0[8];
    int unk8;
    char pad1[0x10];
    int unk1C;
};
}

// FUNCTION: 0x00812030
void Animation::AnimationTree::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x8c;
    *bytes = *bytes + unk1C * 8;
    if (unk8 != 0) {
        Resources* r = reinterpret_cast<Resources*>(&unk8);
        *bytes = *bytes + r->Size();
    }
}
