struct MovieOps {
    void* pad0;
    void (__fastcall *release)(void* self, int zero);
};

class MovieView {
public:
    int pad0[2];
    MovieOps* ops;
};

struct Ptr {
    MovieView* p;
    __forceinline operator MovieView*() const { return p; }
    ~Ptr() {
        if (p) {
            p->ops->release(p, 0);
        }
    }
};

class GuiMovie {
public:
    Ptr GetMovieView();
    void Invoke(const char* method, void* a, void* b, int c);
};

void __cdecl _invalid_parameter_noinfo();

struct MovieNode {
    MovieNode* left;
    MovieNode* parent;
    MovieNode* right;
    GuiMovie* value;
};

struct MovieTree {
    int unk0;
    MovieNode* head;
};

namespace std {
template<class T> struct _Tree_iterator {
    MovieTree* volatile _Mycont;
    MovieNode* volatile _Ptr;
    __forceinline GuiMovie*& operator*() const {
        MovieTree* cont = _Mycont;
        if (cont == 0) {
            _invalid_parameter_noinfo();
        }
        MovieNode* p = _Ptr;
        if (p == cont->head) {
            _invalid_parameter_noinfo();
        }
        return _Myval(p);
    }
    static GuiMovie*& _Myval(MovieNode* n) { return n->value; }
};
template<class A, class B> struct pair {
    A first;
    B second;
    pair();
    inline bool Valid() const { return *(volatile const B*)&second; }
};
}

typedef std::pair<std::_Tree_iterator<GuiMovie*>, bool> MovieIter;

template<class T> class DefaultSet {
public:
    GuiMovie** Begin(MovieIter* out);
    GuiMovie** Next(MovieIter* it);
    int unk0;
    MovieNode* head;
    int size;
    T* defaultValue;
    __forceinline T& Current(MovieIter& it) const {
        if (it.second) {
            MovieTree* owner = it.first._Mycont;
            if (!owner) _invalid_parameter_noinfo();
            MovieNode* node = it.first._Ptr;
            if (node == owner->head) _invalid_parameter_noinfo();
            return node->value;
        }
        return *defaultValue;
    }
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x70];
    DefaultSet<GuiMovie*> movies;
    void ResizeView(MovieView* gfxMovieView);
    void UpdateAllLayouts();
};
}

// FUNCTION: 0x00511D20
void GUI::ScaleformManager::UpdateAllLayouts() {
    MovieIter r;
    DefaultSet<GuiMovie*>* set = &movies;
    set->Begin(&r);
    if (r.second) {
        do {
            GuiMovie* m = movies.Current(r);
            ResizeView(m->GetMovieView());
            m->Invoke("MovieUtils.UpdateAllLayouts", 0, 0, 0);
            set->Next(&r);
        } while (r.second);
    }
}
