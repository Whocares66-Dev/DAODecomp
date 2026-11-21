class GuiMovie { public: ~GuiMovie(); };
void __cdecl operator_delete(void* p);
void __cdecl _invalid_parameter_noinfo();
struct Node { Node* left; Node* parent; Node* right; GuiMovie* value; unsigned char color; unsigned char isnil; };
class GuiMovieSet;
namespace std {
template<class T> class _Tree { public: void _Erase(void*); };
template<class T> class _Tree_const_iterator {
public:
    GuiMovieSet* tree;
    Node* node;
    _Tree_const_iterator(Node* n, GuiMovieSet* t) : tree(t), node(n) {}
    bool operator==(const _Tree_const_iterator& r) const;
    bool operator!=(const _Tree_const_iterator& r) const { return !(*this == r); }
    GuiMovie* const& operator*() const;
    _Tree_const_iterator& operator++() { _Inc(); return *this; }
    void _Inc();
};
}
class GuiMovieSet {
public:
    int unk0;
    Node* head;
    int unk8;
    typedef std::_Tree_const_iterator<GuiMovie*> iterator;
    iterator begin() { return iterator(head->left, this); }
    iterator end() { return iterator(head, this); }
    void DeleteAll();
};
namespace std {
template<class T> inline bool _Tree_const_iterator<T>::operator==(const _Tree_const_iterator& r) const {
    if (!(tree != 0 && tree == r.tree)) _invalid_parameter_noinfo();
    return node == r.node;
}
template<class T> inline GuiMovie* const& _Tree_const_iterator<T>::operator*() const {
    if (!(tree != 0)) _invalid_parameter_noinfo();
    if (!(node != tree->head)) _invalid_parameter_noinfo();
    return node->value;
}
}

namespace std {
template<class T> __declspec(noinline) void _Tree_const_iterator<T>::_Inc() {
    if (!tree) _invalid_parameter_noinfo();
    if (node->isnil) _invalid_parameter_noinfo();
    else if (!node->right->isnil) {
        Node* n = node->right;
        while (!n->left->isnil) n = n->left;
        node = n;
    } else {
        Node* n;
        while (!(n = node->parent)->isnil && node == n->right) node = n;
        node = n;
    }
}
}

// FUNCTION: 0x00512000
void GuiMovieSet::DeleteAll() {
    for (iterator it = begin(); it != end(); ++it) {
        GuiMovie* m = *it;
        if (m) { m->~GuiMovie(); operator_delete(m); }
    }
    ((std::_Tree<int>*)this)->_Erase(head->parent);
    head->parent = head;
    unk8 = 0;
    head->left = head;
    head->right = head;
}

