void __cdecl _invalid_parameter_noinfo();

namespace Multithreading { class Task; }

namespace std {
template<class T> struct greater;
template<class T> struct deque {
    int pad0[4];
    unsigned int size;
    __forceinline bool empty() const { return size == 0; }
};
template<class A, class B> struct pair {
    A first;
    B second;
};
template<class K, class V, class C> struct map {
    void* unk0;
    void* end;
};

template<class T> struct _Tree_const_iterator {
    void _Inc();
    const void* cont;
    T* node;

    __forceinline _Tree_const_iterator(T* p, const void* owner) : node(p) {
        if (!owner) _invalid_parameter_noinfo();
        cont = owner;
    }
    __forceinline bool operator==(const _Tree_const_iterator& right) const {
        if (cont == 0 || cont != right.cont) _invalid_parameter_noinfo();
        return node == right.node;
    }
    __forceinline bool operator!=(const _Tree_const_iterator& right) const {
        return !(*this == right);
    }
    __forceinline typename T::Value& operator*() const {
        if (!cont) _invalid_parameter_noinfo();
        if (node == ((typename T::Map*)cont)->end) _invalid_parameter_noinfo();
        return node->value;
    }
    __forceinline typename T::Value* operator->() const { return &**this; }
    __forceinline _Tree_const_iterator& operator++() { _Inc(); return *this; }
};
}

namespace Multithreading {
class TaskPriorityMap : public std::map<unsigned int, std::deque<Task*>, std::greater<unsigned int> > {
public:
    struct Node {
        typedef std::map<unsigned int, std::deque<Task*>, std::greater<unsigned int> > Map;
        typedef std::pair<const unsigned int, std::deque<Task*> > Value;
        Node* left;
        Node* parent;
        Node* right;
        Value value;
        unsigned char color;
        unsigned char isnil;
    };
    bool IsEmpty();
};
}

template<class T>
void std::_Tree_const_iterator<T>::_Inc()
{
    if (!cont) _invalid_parameter_noinfo();
    if (node->isnil) {
        _invalid_parameter_noinfo();
    } else if (!node->right->isnil) {
        T* p = node->right;
        while (!p->left->isnil) p = p->left;
        node = p;
    } else {
        T* p;
        while (!(p = node->parent)->isnil && node == p->right) node = p;
        node = p;
    }
}

// FUNCTION: 0x004BC080
bool Multithreading::TaskPriorityMap::IsEmpty()
{
    std::_Tree_const_iterator<Node> it(*(Node**)end, this);
    while (true) {
        if (it != std::_Tree_const_iterator<Node>((Node*)end, this)) {
            if (it->second.empty()) {
                ++it;
            } else {
                return false;
            }
        } else {
            return true;
        }
    }
}
