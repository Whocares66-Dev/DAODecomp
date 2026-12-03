#include "GuiMovie.h"
#include "GuiMovieSet.h"
#include "DefaultSet.h"
#include "Eclipse/GuiMovieSet.h"
#include "GFxMovieView.h"
#include "GUI/MovieViewEquals.h"
#include <algorithm>
#include <map>
#include <string>

void __cdecl _invalid_parameter_noinfo();

// Out of line in the exe: the result pairs' constructor (0x005389F0). The
// searches are std::find_if out of line by themselves (0x00511810 over the GUI's
// movies, 0x00528890 over the renderer's movie entries; their loops std::_Find_if
// 0x00511640 and 0x005283E0).
template __declspec(noinline) std::pair<GuiMovieSet::iterator, bool>::pair();
template __declspec(noinline) std::pair<Eclipse::GuiMovieSet::Set::const_iterator, bool>::pair();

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

// From src/GUI/0x00510900_GuiMovieSet_LayerLess.cpp
// FUNCTION: 0x00510900
bool LayerLess::operator()(GuiMovie *a, GuiMovie *b) const
{
    return a->layer < b->layer;
}

// FUNCTION: 0x00511810 std::find_if<std::_Tree::iterator,GUI::MovieViewEquals>
// FUNCTION: 0x00511640 std::_Find_if<std::_Tree::iterator,GUI::MovieViewEquals>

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
std::pair<GuiMovieSet::iterator, bool> GuiMovieSet::Find(GPtr<GFxMovieView> view)
{
    std::pair<iterator, bool> found;
    found.first = std::find_if(movies.begin(), movies.end(), GUI::MovieViewEquals(view));
    if (found.first != movies.end())
        found.second = true;
    return found;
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

inline Eclipse::GuiMovieSet::SameMovie::SameMovie(const GPtr<GFxMovieView> &movie) : movie(movie)
{
}

// From src/GUI/0x00528A30_GuiMovieSet_Find.cpp
// FUNCTION: 0x00528890 std::find_if<std::_Tree::iterator,Eclipse::GuiMovieSet::SameMovie>
// FUNCTION: 0x005283E0 std::_Find_if<std::_Tree::iterator,Eclipse::GuiMovieSet::SameMovie>
// FUNCTION: 0x00528A30
Eclipse::GuiMovieSet::Iterator Eclipse::GuiMovieSet::Find(GPtr<GFxMovieView> movie)
{
    Iterator found;
    found.first = std::find_if(set.begin(), set.end(), SameMovie(movie));
    if (found.first != set.end())
        found.second = true;
    return found;
}

// From src/GUI/0x0052A7B0_GuiMovieSet_GuiMovieSet.cpp
// FUNCTION: 0x0052A7B0
GuiMovieSet::~GuiMovieSet()
{
}
