class GuiMovie {
public:
    void SetActive(bool active);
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

    __forceinline T& Current(Iterator& it, T* const& fallback) const {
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
        if (!defaultValue) _invalid_parameter_noinfo();
        return *fallback;
    }
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x15];
    bool running;
    char pad1[0x70-0x16];
    DefaultSet<GuiMovie*> movies;
    void SetRunning(bool on);
};
}

// FUNCTION: 0x005118C0
void GUI::ScaleformManager::SetRunning(bool on) {
    running = on;
    DefaultSet<GuiMovie*>::Iterator it;
    DefaultSet<GuiMovie*>* set = &movies;
    set->Begin(&it);
    if (it.second) {
        do {
            GuiMovie* movie = set->Current(it, movies.defaultValue);
            movie->SetActive(on);
            set->Next(&it);
        } while (it.second);
    }
}
