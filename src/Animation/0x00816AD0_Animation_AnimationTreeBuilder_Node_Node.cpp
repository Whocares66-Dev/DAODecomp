namespace std {
struct wstring {
    wstring();
    ~wstring();
    char pad[0x1c];
};
}

namespace Animation {
namespace AnimationTreeBuilder {

class Node {
public:
    Node();
    Node(const Node& other);
    ~Node();
    std::wstring name;     // +0x00
    std::wstring text;     // +0x1c
    float unk38;           // +0x38
    int unk3C;             // +0x3c
    int unk40;             // +0x40
    int unk44;             // +0x44
    int unk48;             // +0x48
};

// FUNCTION: 0x00816AD0
Node::Node() {
    unk38 = 0.0f;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = -1;
}

}
}
