class GuiMovie {
public:
    void DeliverTokens(bool paused);
};

void __cdecl _invalid_parameter_noinfo();

template<class T> class DefaultSet;

namespace std {
template<class T> struct _Tree_iterator {
    DefaultSet<T>* volatile owner;
    struct Node {
        Node* unk0;
        Node* head;
        Node* unk8;
        T value;
    };
    Node* volatile node;
};

template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}

template<class T> class DefaultSet {
public:
    typedef std::pair<std::_Tree_iterator<T>, bool> Iterator;
    T& Begin(Iterator* out);
    T& Next(Iterator* it);
    int unk0;
    typename std::_Tree_iterator<T>::Node* head;
    int size;
    T* defaultValue;

    __forceinline T& Current(Iterator& it) const {
        if (it.second) {
            DefaultSet<T>* owner = it.first.owner;
            if (!owner) {
                _invalid_parameter_noinfo();
            }
            typename std::_Tree_iterator<T>::Node* node = it.first.node;
            if (node == owner->head) {
                _invalid_parameter_noinfo();
            }
            return node->value;
        }
        return *defaultValue;
    }
};

namespace GUI {
class ScaleformManager {
public:
    int pad0[0x70 / 4];
    DefaultSet<GuiMovie*> movies;
    void DeliverAllTokens(bool paused);
};
}

// FUNCTION: 0x00511CA0
void GUI::ScaleformManager::DeliverAllTokens(bool paused) {
    DefaultSet<GuiMovie*>::Iterator it;
    DefaultSet<GuiMovie*>* set = &movies;
    set->Begin(&it);
    if (it.second) {
        do {
            GuiMovie* movie = movies.Current(it);
            movie->DeliverTokens(paused);
            set->Next(&it);
        } while (it.second);
    }
}
