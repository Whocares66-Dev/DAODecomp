 #include <algorithm>
namespace std {
class wstring {
public:
    int storage[7];
    wstring& operator=(const wstring& other);
};
}

namespace Animation {
class AnimationTreeBuilder {
public:
    struct Node {
        std::wstring name;
        std::wstring childName;
        float unk38;
        int unk3C;
        int unk40;
        int unk44;
        int unk48;
    };
};
}

// FUNCTION: 0x00816BE0 std::_Fill<Animation::AnimationTreeBuilder::Node *,Animation::AnimationTreeBuilder::Node>
template void std::_Fill(Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, const Animation::AnimationTreeBuilder::Node&);
