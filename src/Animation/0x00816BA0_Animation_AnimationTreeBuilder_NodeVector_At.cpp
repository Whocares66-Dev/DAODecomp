namespace Animation {
namespace AnimationTreeBuilder {

struct Node {
    Node();
    Node(const Node& other);
    ~Node();
    int pad[0x13];
};

}
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template <class T>
struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
    void resize(unsigned int n, T v);
};
}

namespace Animation {
namespace AnimationTreeBuilder {

class NodeVector : public std::vector<Node> {
public:
    static Node s_default;
    void* At(unsigned int i);
};

// FUNCTION: 0x00816BA0
void* NodeVector::At(unsigned int i) {
    if (i < size())
        return &(*this)[i];
    return &s_default;
}

}
}
