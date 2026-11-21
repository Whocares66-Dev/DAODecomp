void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {
class Task;

class TaskDeque {
public:
    int base0;
    int base4;
    int unk8;
    int unkC;
    int unk10;
    Task* PopFront();
};
}

namespace std {
template<class T> struct greater;
template<class T> struct deque;
template<class T> struct _Tree_const_iterator {
    void* cont;
    void* node;
    _Tree_const_iterator(void* n, void* c) { node = n; cont = c; }
    bool operator!=(const _Tree_const_iterator& other) const {
        if (!cont || cont != other.cont) _invalid_parameter_noinfo();
        return node != other.node;
    }
    typename T::Node* operator->() const {
        if (!cont) _invalid_parameter_noinfo();
        if (node == ((T*)cont)->end) _invalid_parameter_noinfo();
        return (typename T::Node*)node;
    }
    void _Inc();
};

template<class K, class V, class C>
struct map {
    void* unk0;
    void* end;
};
}

namespace Multithreading {
class TaskPriorityMap : public std::map<unsigned int, std::deque<Task*>, std::greater<unsigned int> > {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        unsigned int priority;
        TaskDeque deque;
        char color;
        char isNil;
    };

    Task* PopFront();
    static Task* s_nullTask;
};
}

template<class T> void std::_Tree_const_iterator<T>::_Inc()
{
    typedef Multithreading::TaskPriorityMap::Node N;
    N* p = (N*)node;
    if (!cont) _invalid_parameter_noinfo();
    if (p->isNil) _invalid_parameter_noinfo();
    else if (!p->right->isNil) {
        p = p->right;
        while (!p->left->isNil) p = p->left;
        node = p;
    } else {
        N* parent;
        while (!(parent = p->parent)->isNil && p == parent->right)
            p = parent;
        node = parent;
    }
}

// FUNCTION: 0x004BC540
Multithreading::Task* Multithreading::TaskPriorityMap::PopFront()
{
    std::_Tree_const_iterator<TaskPriorityMap> it(*(void**)end, this);
    for (; it != std::_Tree_const_iterator<TaskPriorityMap>(end, this); it._Inc()) {
        if (it->deque.unk10 != 0)
            return it->deque.PopFront();
    }
    return s_nullTask;
}
