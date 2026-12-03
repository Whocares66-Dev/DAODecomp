#include "GuiMovie.h"
#include "GuiMovieSet.h"
#include "DefaultSet.h"
#include <algorithm>
#include "GUI/MovieViewEquals.h"
#include <map>
#include <string>

namespace std
{
template <> GuiMovieIter __cdecl find_if(GuiMovieIter first, GuiMovieIter last, SameViewPred pred);
}

// 0x00528890: std::find_if<GuiMovieSet::iterator, MoviePred> taking predicate
// by value (address library misnames it std::find<?,?>, whose standard
// signature takes const _Ty&).
Iter __cdecl FUN_00528890(Iter first, Iter last, ViewRef val);
Iter *__cdecl FUN_005283E0(Iter *out, Iter first, Iter last, ViewRef val);

void __cdecl _invalid_parameter_noinfo();

typedef std::multimap<std::wstring, void *>::_Mybase DAO_WStringMultimapTree;

struct GuiMovieAdvanceIterator
{
    DAO_WStringMultimapTree::const_iterator position;
    unsigned char valid;
};

struct GuiMovieTreeAccess : GuiMovieSet::Set::_Mybase
{
    typedef _Nodeptr NodePointer;
};

template __declspec(noinline) void GuiMovieSet::Set::_Mybase::_Erase(GuiMovieTreeAccess::NodePointer);

static __forceinline void CheckSame(void *c, void *self)
{
    if (c == 0 || c != self)
        _invalid_parameter_noinfo();
}

// the folded zero-initialising constructor 0x005389F0 (pair<iterator, bool> default constructor)
PairIB::PairIB() : first(0), second(0), flag(false)
{
}

// FUNCTION: 0x00511640
template <> GuiMovieIter __cdecl std::find_if(GuiMovieIter first, GuiMovieIter last, SameViewPred pred)
{
    for (;;)
    {
        CheckSame(first.cont, last.cont);
        if (first.node == last.node)
            break;
        if (first.cont == 0)
            _invalid_parameter_noinfo();
        if (first.node == reinterpret_cast<void **>(first.cont)[1])
            _invalid_parameter_noinfo();
        if (reinterpret_cast<GUI::MovieViewEquals *>(&pred)->operator()(*(GuiMovie **)((char *)first.node + 0xc)))
            break;
        reinterpret_cast<GuiMovieSet::iterator *>(&first)->_Inc();
    }
    return first;
}

// From src/GUI/0x00510900_GuiMovieSet_LayerLess.cpp
// FUNCTION: 0x00510900
bool LayerLess::operator()(GuiMovie *a, GuiMovie *b) const
{
    return a->layer < b->layer;
}

// From src/GUI/0x00511810_GuiMovieSet_FindByView.cpp
// FUNCTION: 0x00511810
GuiMovieIter *__cdecl GuiMovieSet::FindByView(GuiMovieIter *__restrict out, GuiMovieIter first, GuiMovieIter last,
                                              SameViewPred pred)
{
    *out = std::find_if(first, last, pred);
    return out;
}

// From src/GUI/0x00512000_GuiMovieSet_DeleteAll.cpp
// FUNCTION: 0x00512000
void GuiMovieSet::DeleteAll()
{
    for (iterator it = movies.begin(); it != movies.end(); ++it)
    {
        GuiMovie *m = *it;
        delete m;
    }
    movies.clear();
}

// From src/GUI/0x00512100_GuiMovieSet_Find.cpp
// FUNCTION: 0x00512100
PairIB GuiMovieSet::Find(ViewRef view)
{
    void *buf[2];
    PairIB r;
    Iter *pr = (Iter *)FindByView(buf, Iter(this, *(void **)reinterpret_cast<void **>(this)[1]),
                                  Iter(this, reinterpret_cast<void **>(this)[1]), view);
    r.first = pr->cont;
    r.second = pr->node;
    Iter e(this, reinterpret_cast<void **>(this)[1]);
    CheckSame(r.first, this);
    if (r.second != e.node)
        r.flag = true;
    return r;
}

// From src/GUI/0x005145C0_GuiMovieSet_Insert.cpp
// FUNCTION: 0x005145C0
template <> void DefaultSet<GuiMovie *>::Insert(GuiMovie *const *record)
{
    reinterpret_cast<GuiMovieSet::Set *>(&set)->insert(*record);
}

// From src/GUI/0x00528380_GuiMovieSet_Advance.cpp
// FUNCTION: 0x00528380
void *GuiMovieSet::Advance(void *iterator)
{
    GuiMovieAdvanceIterator *state = (GuiMovieAdvanceIterator *)iterator;
    DAO_WStringMultimapTree::const_iterator *it = &state->position;
    if (state->valid != 0)
    {
        it->_Inc();
        void *head = reinterpret_cast<void **>(this)[1];
        if (it->_Mycont == 0 || it->_Mycont != (std::_Container_base *)this)
            _invalid_parameter_noinfo();
        if ((void *)it->_Mynode() == head)
        {
            state->valid = 0;
        }
        else
        {
            if (it->_Mycont == 0)
                _invalid_parameter_noinfo();
            if (it->_Mynode() == reinterpret_cast<void *const *>(it->_Mycont)[1])
                _invalid_parameter_noinfo();
            return (char *)it->_Mynode() + 0xc;
        }
    }
    return unkC;
}

// FUNCTION: 0x005283E0
Iter *__cdecl FUN_005283E0(Iter *out, Iter first, Iter last, ViewRef val)
{
    for (;;)
    {
        CheckSame(first.cont, last.cont);
        if (first.node == last.node)
            break;
        if (first.cont == 0)
            _invalid_parameter_noinfo();
        if (first.node == reinterpret_cast<void **>(first.cont)[1])
            _invalid_parameter_noinfo();
        if (*(void **)((char *)first.node + 0xc) == val.p)
            break;
        reinterpret_cast<DAO_WStringMultimapTree::const_iterator *>(&first)->_Inc();
    }
    out->node = first.node;
    out->cont = first.cont;
    return out;
}

// FUNCTION: 0x00528890
Iter __cdecl FUN_00528890(Iter first, Iter last, ViewRef val)
{
    void *buf[2];
    return *FUN_005283E0((Iter *)buf, first, last, val);
}

// From src/GUI/0x00528A30_GuiMovieSet_Find.cpp
// FUNCTION: 0x00528A30
PairIB GuiMovieSet::Find(MovieRef movie)
{
    void *buf[2];
    PairIB r;
    const Iter &pr = (const Iter &)FUN_00528890(Iter(this, *(void **)reinterpret_cast<void **>(this)[1]),
                           Iter(this, reinterpret_cast<void **>(this)[1]), movie);
    r.first = pr.cont;
    r.second = pr.node;
    Iter e(this, reinterpret_cast<void **>(this)[1]);
    CheckSame(r.first, this);
    if (r.second != e.node)
        r.flag = true;
    return r;
}

// From src/GUI/0x0052A7B0_GuiMovieSet_GuiMovieSet.cpp
// FUNCTION: 0x0052A7B0
GuiMovieSet::~GuiMovieSet()
{
}
