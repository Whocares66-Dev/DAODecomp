#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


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

// FUNCTION: 0x008169F0
Node::Node(const Node& other) : name(other.name), text(other.text) {
    unk38 = other.unk38;
    unk3C = other.unk3C;
    unk40 = other.unk40;
    unk44 = other.unk44;
    unk48 = other.unk48;
}

}
}
