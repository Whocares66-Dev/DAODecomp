// Candidate for 0x0088FB30 InputModeGroup::InputModeGroup(const InputModeGroup&).

namespace std {
template <class K, class V>
class map {
public:
    map(const map& other);
    ~map();
    void* head;
    unsigned size;
    int unk8;
};
}

class InputModeGroup {
public:
    class TextSet {
    public:
        TextSet(const TextSet& other);
        ~TextSet();
        char pad0[0x2c];
    };
    struct Pair4 {
        std::map<unsigned int, unsigned int> m;
        int a;
        unsigned char b;
        Pair4(const Pair4& o) : m(o.m), a(o.a), b(o.b) {}
        ~Pair4();
    };
    unsigned char unk0;
    unsigned char unk1;
    Pair4 p1;
    Pair4 p2;
    bool allowAllText;
    char pad2d[3];
    TextSet unkText30;
    TextSet unkText5c;
    InputModeGroup(const InputModeGroup& other);
};

// FUNCTION: 0x0088FB30
InputModeGroup::InputModeGroup(const InputModeGroup& other)
    : unk0(other.unk0), unk1(other.unk1), p1(other.p1),
      p2(other.p2), allowAllText(other.allowAllText),
      unkText30(other.unkText30), unkText5c(other.unkText5c)
{
}
