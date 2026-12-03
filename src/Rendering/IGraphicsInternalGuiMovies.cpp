#include "Eclipse/IGraphicsInternal.h"
#include "GFxMovieView.h"
#include "GuiMovieRef.h"
#include "Resources.h"
#include <intrin.h>

// The set keeps the movies ordered by layer (the tree compares +0x04).
inline bool operator<(const GuiMovieEntry &left, const GuiMovieEntry &right)
{
    return left.layer < right.layer;
}
typedef Eclipse::GuiMovieSet::Set::_Mybase GuiMovieTree;
// FUNCTION: 0x0052B300 std::_Tree<std::_Tset_traits<GuiMovieEntry,std::less<GuiMovieEntry>,std::allocator<GuiMovieEntry>,1> >::insert
template __declspec(noinline) std::pair<GuiMovieTree::iterator, bool> GuiMovieTree::insert(const GuiMovieEntry &);
// FUNCTION: 0x005290E0 std::_Tree<std::_Tset_traits<GuiMovieEntry,std::less<GuiMovieEntry>,std::allocator<GuiMovieEntry>,1> >::erase
template __declspec(noinline) GuiMovieTree::iterator GuiMovieTree::erase(GuiMovieTree::iterator);
template __declspec(noinline) std::pair<Eclipse::GuiMovieSet::Set::const_iterator, bool>::pair();
template __declspec(noinline) void std::vector<GuiMovieEntry>::_Tidy();
// FUNCTION: 0x0052BB30 ECBase::ECDynArray<GuiMovieEntry>::ECDynArray
template ECBase::ECDynArray<GuiMovieEntry>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<GuiMovieEntry>::~ECDynArray()
{
}

// FUNCTION: 0x0052B490
void Eclipse::IGraphicsInternal::AddGuiMovie(GPtr<GFxMovieView> view, int layer,
                                             const Multithreading::SynchSafePointer<int> &renderTarget)
{
    if (view.GetPtr() == 0)
        return;
    if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId)
    {
        bool found;
        // Release the temporary movie reference before testing the lookup result.
        {
            Eclipse::GuiMovieSet::Iterator result = guiMovies.Find(GuiMovieRef(view).movie);
            found = result.second;
        }
        if (!found)
            guiMovies.Insert(GuiMovieEntry(view, layer, renderTarget));
    }
}

// FUNCTION: 0x0052A310
inline GuiMovieEntry::GuiMovieEntry() : layer(-1), safePtr(0)
{
}

// FUNCTION: 0x00528F30
inline GuiMovieEntry::~GuiMovieEntry()
{
}

static __forceinline GuiMovieEntry &MixGuiMovieAt(ECBase::ECDynArray<GuiMovieEntry> &movies, unsigned int index)
{
    return movies.RawFirst() && index < movies.size() ? movies.ElementAt(index)
                                                      : Eclipse::IGraphicsInternal::s_nullMixGuiMovie;
}

// FUNCTION: 0x0052BBA0
void Eclipse::IGraphicsInternal::MarkMixGuiMoviesDirty()
{
    DefaultSet<GuiMovieEntry>::Iterator it;
    ECBase::ECDynArray<GuiMovieEntry> movies(0);
    DefaultSet<GuiMovieEntry> *set = &guiMovies;
    set->Begin(it);
    while (it.second)
    {
        const GuiMovieEntry *entry;
        if (it.second)
        {
            // Validate the checked iterator's owner before reading its position.
            typedef Eclipse::GuiMovieSet::Set MovieSet;
            const MovieSet::_Mybase *owner = static_cast<const MovieSet::_Mybase *>(it.first._Mycont);
            _ReadWriteBarrier();
            if (owner == 0)
                _invalid_parameter_noinfo();
            __assume(owner != 0);
            const MovieSet::const_iterator position(it.first._Mynode(), owner);
            _ReadWriteBarrier();
            entry = &*position;
        }
        else
            entry = guiMovies.defaultValue;
        if (entry->safePtr.target)
        {
            set->Erase(it);
            movies.push_back(GuiMovieEntry(*entry));
            MixGuiMovieAt(movies, movies.size() - 1).dirty = true;
        }
        guiMovies.Advance(it);
    }

    unsigned int count = movies.size();
    for (unsigned int i = 0; i < count; ++i)
        set->Insert(MixGuiMovieAt(movies, i));
}

// FUNCTION: 0x0052B440
void DefaultSet<GuiMovieEntry>::Insert(const GuiMovieEntry &entry)
{
    set.insert(entry);
}

// Erases the element the iterator points at; the result is the next element (valid unless it is the end).
// FUNCTION: 0x005293D0
DefaultSet<GuiMovieEntry>::Iterator DefaultSet<GuiMovieEntry>::Erase(Iterator &it)
{
    Iterator result;
    if (it.second)
    {
        it.second = false;
        result.first = set.Set::_Mybase::erase((Set::_Mybase::iterator &)it.first);
        if (result.first != set.end())
            result.second = true;
    }
    return result;
}

GuiMovieEntry Eclipse::IGraphicsInternal::s_nullMixGuiMovie;
