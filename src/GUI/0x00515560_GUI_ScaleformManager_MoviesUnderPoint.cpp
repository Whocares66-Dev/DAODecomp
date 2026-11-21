namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
};
}

typedef void (__fastcall *GFxMovieViewFn)(void* self, int arg);

class GFxMovieView {
public:
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0C();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* unk1C();
    virtual void* unk20();
    virtual void* unk24();
    virtual void* unk28();
    virtual void* unk2C();
    virtual void* unk30();
    virtual void* unk34();
    virtual void* unk38();
    virtual void* unk3C();
    virtual void* unk40();
    virtual void* unk44();
    virtual void* unk48();
    virtual void* unk4C();
    virtual void* unk50();
    virtual void* unk54();
    virtual void* unk58();
    virtual void* unk5C();
    virtual void* unk60();
    virtual void* unk64();
    virtual void* unk68();
    virtual void* unk6C();
    virtual void* unk70();
    virtual void* unk74();
    virtual void* unk78();
    virtual void* unk7C();
    virtual void* unk80();
    virtual void* unk84();
    virtual void* unk88();
    virtual void* unk8C();
    virtual void* unk90();
    virtual void* unk94();
    virtual void* unk98();
    virtual void* unk9C();
    virtual void* unkA0();
    virtual bool HitTest(float x, float y, int flags);
    int pad4;
    GFxMovieViewFn* cb;
};

struct Ptr {
    GFxMovieView* p;
    Ptr() : p(0) {}
    Ptr(const Ptr& o) : p(o.p) {}
    ~Ptr() {
        if (p) {
            p->cb[1](p, 0);
        }
    }
    GFxMovieView* operator->() const { return p; }
};

class GuiMovie {
public:
    char pad0[0x28];
    bool active;
    Ptr GetMovieView();
};

void __cdecl _invalid_parameter_noinfo();

template<class T> class DefaultSet;
namespace std {
template<class T> struct _Tree_iterator {
    DefaultSet<T>* owner;
    struct Node { Node* left; Node* parent; Node* right; T value; };
    Node* node;
    __forceinline T& operator*() const {
        DefaultSet<T>* ownerCopy = (DefaultSet<T>* volatile&)owner;
        if (!ownerCopy) _invalid_parameter_noinfo();
        Node* nodeCopy = (Node* volatile&)node;
        if (nodeCopy == ownerCopy->head) _invalid_parameter_noinfo();
        return nodeCopy->value;
    }
};
template<class A, class B> struct pair { A first; B second;  };
}
template<class T> class DefaultSet {
public:
    int unk0;
    typename std::_Tree_iterator<T>::Node* head;
    int size;
    T* defaultValue;
    typedef std::pair<std::_Tree_iterator<T>, bool> Cursor;
    const T& Begin(Cursor* it);
    const T& Next(Cursor* it);
    __forceinline T& Current(Cursor& it) {
        if (it.second) return *it.first;
        return *defaultValue;
    }
};

struct Point {
    int x;
    int y;
    int GetX() const { return x; }
    int GetY() const { return y; }
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x70];
    DefaultSet<GuiMovie*> movies;
    void MoviesUnderPoint(const Point& point, std::vector<GuiMovie*>& outVector);
};
}

// FUNCTION: 0x00515560
void GUI::ScaleformManager::MoviesUnderPoint(const Point& point, std::vector<GuiMovie*>& outVector) {
    struct { GuiMovie* movie; DefaultSet<GuiMovie*>::Cursor it; } state;
    state.it.first.owner = 0; state.it.first.node = 0; state.it.second = false;
    movies.Begin(&state.it);
    while (state.it.second) {
        GuiMovie*& current = movies.Current(state.it);
        if (current->active ? ((state.movie = current), true) : ((state.movie = current), false)) {
            bool hit = state.movie->GetMovieView()->HitTest((float)point.GetX(), (float)point.GetY(), 3);
            if (hit) {
                outVector.push_back(state.movie);
            }
        }
        movies.Next(&state.it);
    }
}
