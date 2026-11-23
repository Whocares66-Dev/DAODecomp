#include "../../include/GuiMovieSet.h"
#include <map>
#include <string>

struct GuiMovieIter {
    void* cont;
    void* node;
    GuiMovieIter& operator=(const GuiMovieIter& o) {
        cont = o.cont;
        node = o.node;
        return *this;
    }
};

struct SameViewPred {
    void* view;
    SameViewPred(const SameViewPred& o) {
        void* v = o.view;
        if (v != 0) {
            (**(void (__thiscall***)(void*))((char*)v + 8))(v);
        }
        view = v;
    }
    ~SameViewPred() {
        if (view != 0) {
            void** vt = *(void***)((char*)view + 8);
            ((void (__fastcall*)(void*, int))vt[1])(view, 0);
        }
    }
};

namespace std {
GuiMovieIter* __cdecl find_if(GuiMovieIter* out, GuiMovieIter first, GuiMovieIter last, SameViewPred pred);
}

void __cdecl operator_delete(void* p);

void __cdecl _invalid_parameter_noinfo();

#include <set>
typedef std::multimap<std::wstring, void*>::_Mybase DAO_WStringMultimapTree;

struct GuiMovieTreeAccess : std::set<GuiMovie*>::_Mybase {
    using std::set<GuiMovie*>::_Mybase::_Erase;
    typedef _Nodeptr NodePointer;
};

template<>
void std::set<GuiMovie*>::_Mybase::_Erase(GuiMovieTreeAccess::NodePointer);

struct GuiMovieAdvanceIterator {
    DAO_WStringMultimapTree::const_iterator position;
    unsigned char valid;
};

namespace std {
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

__forceinline GuiMovieSet::iterator GuiMovieSet::begin() { return iterator(head->left, this); }
__forceinline GuiMovieSet::iterator GuiMovieSet::end() { return iterator(head, this); }

namespace std {
template<class T> inline bool _Tree_const_iterator<T>::operator==(const _Tree_const_iterator& r) const {
    if (!(tree != 0 && tree == r.tree)) _invalid_parameter_noinfo();
    return node == r.node;
}
}

namespace std {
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

static __forceinline void CheckSame(void* c, void* self)
{
    if (c == 0 || c != self)
        _invalid_parameter_noinfo();
}

namespace std {
void* __cdecl find(void* out, Iter first, Iter last, ViewRef val);
}

struct ECMemory {
    static void operator_delete(void* p);
};

// From src/GUI/0x00510900_GuiMovieSet_LayerLess.cpp
// FUNCTION: 0x00510900
bool __stdcall GuiMovieSet::LayerLess(GuiMovie* a, GuiMovie* b)
{
    return a->layer < b->layer;
}

// From src/GUI/0x00511810_GuiMovieSet_FindByView.cpp
// FUNCTION: 0x00511810
GuiMovieIter* __cdecl GuiMovieSet::FindByView(GuiMovieIter* __restrict out, GuiMovieIter first, GuiMovieIter last, SameViewPred pred)
{
    GuiMovieIter tmp;
    GuiMovieIter* r = std::find_if(&tmp, first, last, pred);
    out->cont = r->cont;
    out->node = r->node;
    return out;
}

// From src/GUI/0x00512000_GuiMovieSet_DeleteAll.cpp
// FUNCTION: 0x00512000
void GuiMovieSet::DeleteAll() {
    for (iterator it = begin(); it != end(); ++it) {
        GuiMovie* m = *it;
        if (m) { m->~GuiMovie(); operator_delete(m); }
    }
    ((GuiMovieTreeAccess*)this)->_Erase((GuiMovieTreeAccess::NodePointer)head->parent);
    head->parent = head;
    unk8 = 0;
    head->left = head;
    head->right = head;
}

// From src/GUI/0x00512100_GuiMovieSet_Find.cpp
// FUNCTION: 0x00512100
PairIB GuiMovieSet::Find(ViewRef view)
{
    void* buf[2];
    PairIB r;
    Iter* pr = (Iter*)FindByView(buf, Iter(this, *(void**)unk4), Iter(this, unk4), view);
    r.first = pr->cont;
    r.second = pr->node;
    Iter e(this, unk4);
    CheckSame(r.first, this);
    if (r.second != e.node)
        r.flag = true;
    return r;
}

// From src/GUI/0x005145C0_GuiMovieSet_Insert.cpp
// FUNCTION: 0x005145C0
void GuiMovieSet::Insert(void* record)
{
    FUN_00513CF0(record);
}

// From src/GUI/0x00528380_GuiMovieSet_Advance.cpp
// FUNCTION: 0x00528380
void* GuiMovieSet::Advance(void* iterator)
{
 GuiMovieAdvanceIterator* state = (GuiMovieAdvanceIterator*)iterator;
 DAO_WStringMultimapTree::const_iterator* it = &state->position;
 if (state->valid != 0) {
  it->_Inc();
  int* h = (int*)head;
  if (it->_Mycont == 0 || it->_Mycont != (std::_Container_base*)this) _invalid_parameter_noinfo();
  if ((void*)it->_Mynode() == h) {
   state->valid = 0;
  } else {
   if (it->_Mycont == 0) _invalid_parameter_noinfo();
   if (it->_Mynode() == (void*)((GuiMovieSet*)it->_Mycont)->head) _invalid_parameter_noinfo();
   return (char*)it->_Mynode() + 0xc;
  }
 }
 return unkC;
}

// From src/GUI/0x00528A30_GuiMovieSet_Find.cpp
// FUNCTION: 0x00528A30
PairIB GuiMovieSet::Find(MovieRef movie)
{
    void* buf[2];
    PairIB r;
    Iter* pr = (Iter*)std::find(buf, Iter(this, *(void**)unk4), Iter(this, unk4), movie);
    r.first = pr->cont;
    r.second = pr->node;
    Iter e(this, unk4);
    CheckSame(r.first, this);
    if (r.second != e.node)
        r.flag = true;
    return r;
}

// From src/GUI/0x0052A7B0_GuiMovieSet_GuiMovieSet.cpp
// FUNCTION: 0x0052A7B0
GuiMovieSet::~GuiMovieSet()
{
    int local[2];
    FUN_00529440(local, Iter(this, head->left), Iter(this, head));
    ECMemory::operator_delete(head);
    head = 0;
    unk8 = 0;
}

