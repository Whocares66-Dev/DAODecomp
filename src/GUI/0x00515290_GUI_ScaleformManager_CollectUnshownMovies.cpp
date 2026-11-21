class GuiMovie {
public:
    bool IsShown() const;
};
void __cdecl _invalid_parameter_noinfo();
template<class T> class DefaultSet;
namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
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
            if (!owner) _invalid_parameter_noinfo();
            typename std::_Tree_iterator<T>::Node* node = it.first.node;
            if (node == owner->head) _invalid_parameter_noinfo();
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
    void CollectUnshownMovies(std::vector<unsigned int>* outVector);
};
}
// FUNCTION: 0x00515290
void GUI::ScaleformManager::CollectUnshownMovies(std::vector<unsigned int>* outVector) {
    GuiMovie* movie;
    DefaultSet<GuiMovie*>::Iterator it;
    DefaultSet<GuiMovie*>* set = &movies;
    set->Begin(&it);
    if (it.second) {
        do {
            movie = movies.Current(it);
            if (!movie->IsShown()) {
                outVector->push_back((const unsigned int&)movie);
            }
            set->Next(&it);
        } while (it.second);
    }
}
