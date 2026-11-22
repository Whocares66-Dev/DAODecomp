// Candidate for 0x00516760 GUI::ScaleformManager::Update. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};

template<class T>
class vector {
public:
    int pad[4];
    bool empty();
    T* back();
};
}

void __cdecl _invalid_parameter_noinfo();

class GuiMovie;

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

class GuiMovie {
public:
    char pad0[0xe4];
    std::wstring cursorName;
    bool IsShown() const;
    void Step(float a, float b, bool c);
};

class IGUISystem {
public:
    virtual void u00(); virtual void u01(); virtual void u02(); virtual void u03(); virtual void u04();
    virtual void u05(); virtual void u06(); virtual void u07(); virtual void u08(); virtual void u09();
    virtual void u0a(); virtual void u0b(); virtual void u0c(); virtual void u0d(); virtual void u0e();
    virtual void u0f(); virtual void u10(); virtual void u11(); virtual void u12(); virtual void u13();
    virtual void u14(); virtual void u15(); virtual void u16(); virtual void u17(); virtual void u18();
    virtual void u19(); virtual void u1a(); virtual void u1b(); virtual void u1c(); virtual void u1d();
    virtual void u1e(); virtual void u1f(); virtual void u20(); virtual void u21(); virtual void u22();
    virtual void u23(); virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28(); virtual void u29(); virtual void u2a(); virtual void u2b(); virtual void u2c();
    virtual void u2d(); virtual void u2e(); virtual void u2f(); virtual void u30(); virtual void u31();
    virtual void u32(); virtual void u33(); virtual void u34(); virtual void u35(); virtual void u36();
    virtual void u37(); virtual void u38(); virtual void u39(); virtual void u3a(); virtual void u3b();
    virtual void u3c(); virtual void u3d(); virtual void u3e(); virtual void u3f(); virtual void u40();
    virtual void u41(); virtual void u42(); virtual void u43(); virtual void u44();
    virtual void SetCursor(void* name);
};

class CClientExoApp {
public:
    char pad0[0x158];
    IGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x15];
    bool running;
    char pad1[0x70 - 0x16];
    DefaultSet<GuiMovie*> movies;
    std::vector<GuiMovie*> hoveredMovies;
    char pad3[0xa0 - 0x90];
    GuiMovie* pressedMovie;
    void SendKeysAndText();
    void SendMouseMoves();
    bool MouseOverInterface();
    void RemoveUnshownMovies();
    void Update(float param_1, float param_2, bool param_3);
};
}

// FUNCTION: 0x00516760
void GUI::ScaleformManager::Update(float param_1, float param_2, bool param_3)
{
    static bool s_updateAlways = true;
    static bool s_updatePending;
    GUI::ScaleformManager* self = this;
    self->SendKeysAndText();
    if (!self->running) {
        return;
    }
    self->SendMouseMoves();
    if (!self->running) {
        return;
    }
    if (!s_updateAlways && !s_updatePending) {
        return;
    }
    DefaultSet<GuiMovie*>::Iterator it;
    DefaultSet<GuiMovie*>* set = &self->movies;
    set->Begin(&it);
    if (it.second) {
        do {
            GuiMovie* m = set->Current(it);
            if (m->IsShown()) m->Step(param_1, param_2, param_3);
            set->Next(&it);
        } while (it.second);
    }
    bool over = MouseOverInterface();
    CClientExoApp* app = g_clientExoApp;
    if (over && app->guiSystem != 0) {
        GuiMovie* cursor;
        if (hoveredMovies.empty()) cursor = 0;
        else { cursor = *hoveredMovies.back(); app = g_clientExoApp; }
        GuiMovie* pressed = pressedMovie;
        IGUISystem* gs = app->guiSystem;
        if (pressed != 0) {
            gs->SetCursor(&pressed->cursorName);
        } else if (cursor != 0) {
            gs->SetCursor(&cursor->cursorName);
        }
    } else {
        IGUISystem* gs = app->guiSystem;
        if (gs != 0) {
            std::wstring s("standard");
            gs->SetCursor(&s);
        }
    }
    if (!param_3) {
        RemoveUnshownMovies();
    }
    s_updatePending = 0;
}
