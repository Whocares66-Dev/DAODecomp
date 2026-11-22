#include <intrin.h>
#include "Eclipse/IGraphics.h"
#include "GuiMovieSet.h"

void __cdecl _invalid_parameter_noinfo();
class GFxMovieView;

template<class T>
struct GPtr {
    T* pObject;

    ~GPtr() {
        if (pObject) {
            void** methods = *reinterpret_cast<void***>(reinterpret_cast<char*>(pObject) + 8);
            typedef void (__fastcall *Release)(T*, int);
            reinterpret_cast<Release>(methods[1])(pObject, 0);
        }
    }
};

namespace Multithreading {
template<class T>
struct SynchSafePointer {
    T* target;
    unsigned char weak;

    void Release();
    ~SynchSafePointer() { Release(); }
};
}

struct GuiMovieEntry {
    GPtr<GFxMovieView> first;
    int unk4;
    Multithreading::SynchSafePointer<int> safePtr;
    bool dirty;

    GuiMovieEntry(const GuiMovieEntry&);
};

namespace std {
template<class T>
struct _Tree_iterator {
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        T value;
    };

    struct Container {
        void* unk0;
        Node* head;
    };

    Container* owner;
    Node* node;

};

template<class A, class B>
struct pair {
    A first;
    B second;
    pair();
};

template<class T>
struct _Tree {
    void insert(const T&);
};

template<class T>
struct set : _Tree<T> {
    typedef pair<_Tree_iterator<T>, bool> Cursor;
    Cursor FUN_005293D0(Cursor*);
};

template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;

    vector(unsigned);
    void push_back(const T&);
    void _Tidy();
    ~vector() { _Tidy(); }

    unsigned size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) {
        if (i >= size())
            _invalid_parameter_noinfo();
        return first[i];
    }
};
}

template<class T>
struct DefaultSet {
    const T& Begin(std::pair<std::_Tree_iterator<T>, bool>*);
};

namespace Eclipse {
class IGraphicsInternal : public IGraphics {
public:
    char pad4[0xf0];
    GuiMovieSet guiMovies;
    static GuiMovieEntry s_nullMixGuiMovie;

    virtual void MarkMixGuiMoviesDirty();

    typedef std::set<GuiMovieEntry>::Cursor MovieCursor;
    __forceinline GuiMovieEntry& At(std::vector<GuiMovieEntry>& movies, unsigned i) {
        return movies.first && i < movies.size() ? movies[i] : s_nullMixGuiMovie;
    }
};
}

// FUNCTION: 0x0052BBA0
void Eclipse::IGraphicsInternal::MarkMixGuiMoviesDirty() {
    MovieCursor it;
    std::vector<GuiMovieEntry> movies(0);
    GuiMovieSet* set = &guiMovies;
    reinterpret_cast<DefaultSet<GuiMovieEntry>*>(set)->Begin(&it);
    while (it.second) {
        const GuiMovieEntry* entry;
        // The set returns its default movie when the cursor has no current value.
        if (it.second) {
            typedef std::_Tree_iterator<GuiMovieEntry> Iterator;
            Iterator::Container* owner = it.first.owner;
            _ReadWriteBarrier();
            if (!owner)
                _invalid_parameter_noinfo();
            Iterator::Node* node = it.first.node;
            _ReadWriteBarrier();
            if (node == owner->head)
                _invalid_parameter_noinfo();
            entry = &node->value;
        } else {
            entry = static_cast<const GuiMovieEntry*>(guiMovies.unkC);
        }
        if (entry->safePtr.target) {
            reinterpret_cast<std::set<GuiMovieEntry>*>(set)->FUN_005293D0(&it);
            movies.push_back(GuiMovieEntry(*entry));
            At(movies, movies.size() - 1).dirty = true;
        }
        guiMovies.Advance(&it);
    }

    unsigned count = movies.size();
    for (unsigned i = 0; i < count; ++i)
        reinterpret_cast<std::_Tree<GuiMovieEntry>*>(set)->insert(At(movies, i));
}

