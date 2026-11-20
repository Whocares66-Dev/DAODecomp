extern "C" void __cdecl _invalid_parameter_noinfo();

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

namespace std {
template <class T>
struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

namespace Animation {
namespace AnimationTreeBuilder {

class NodeVector : public std::vector<Node> {
public:
    static Node s_default;
    Node* Back();
};

struct CheckedNodeIterator {
    const NodeVector* _Mycont;
    Node* _Myptr;

    __forceinline CheckedNodeIterator(Node* p, const NodeVector* c) {
        if (!(c != 0 && c->_Myfirst <= p && p <= c->_Mylast)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline CheckedNodeIterator operator-(int off) const {
        CheckedNodeIterator tmp = *this;
        if (!(tmp._Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(tmp._Myptr - off <= tmp._Mycont->_Mylast && tmp._Myptr - off >= tmp._Mycont->_Myfirst)) {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr -= off;
        return tmp;
    }

    Node& operator*() const {
        if (!(_Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(_Myptr < _Mycont->_Mylast)) {
            _invalid_parameter_noinfo();
        }
        return *_Myptr;
    }
};

// FUNCTION: 0x00816FE0
Node* NodeVector::Back()
{
    if (_Myfirst != 0) {
        Node* end = _Mylast;
        if ((end - _Myfirst) != 0) {
            CheckedNodeIterator it(end, this);
            return &*(it - 1);
        }
    }
    return &s_default;
}

}
}
