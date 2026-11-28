#include <set>
#include "Eclipse/IGraphics.h"
#include "GuiMovieSet.h"
#include "DefaultSet.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "gfx/GFxPlayer.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

void __cdecl _invalid_parameter_noinfo();

struct GuiMovieEntry
{
    GPtr<GFxMovieView> first;
    int unk4;
    Multithreading::SynchSafePointer<int> safePtr;
    bool dirty;

    GuiMovieEntry();
    GuiMovieEntry(const GuiMovieEntry &);
};

template <> std::pair<std::set<GuiMovieEntry>::const_iterator, bool>::pair();

template <> void std::vector<GuiMovieEntry>::_Tidy();

template <> __forceinline ECBase::ECDynArray<GuiMovieEntry>::~ECDynArray()
{
}

struct GuiMovieSetOps
{
    typedef DefaultSet<GuiMovieEntry>::Iterator Cursor;
    Cursor FUN_005293D0(Cursor *);
    void FUN_0052B440(const GuiMovieEntry &);
};

namespace Eclipse
{
class IGraphicsInternal : public IGraphics
{
  public:
    char pad4[0xf0];
    GuiMovieSet guiMovies;
    static GuiMovieEntry s_nullMixGuiMovie;

    virtual void MarkMixGuiMoviesDirty();

    typedef DefaultSet<GuiMovieEntry>::Iterator MovieCursor;
    __forceinline GuiMovieEntry &At(ECBase::ECDynArray<GuiMovieEntry> &movies, unsigned i)
    {
        return movies.RawFirst() && i < movies.size() ? movies.ElementAt(i) : s_nullMixGuiMovie;
    }
};
} // namespace Eclipse

// FUNCTION: 0x0052BBA0
void Eclipse::IGraphicsInternal::MarkMixGuiMoviesDirty()
{
    MovieCursor it;
    ECBase::ECDynArray<GuiMovieEntry> movies(0);
    GuiMovieSet *set = &guiMovies;
    reinterpret_cast<DefaultSet<GuiMovieEntry> *>(set)->Begin(it);
    while (it.second)
    {
        const GuiMovieEntry *entry;
        // The set returns its default movie when the cursor has no current value.
        if (it.second)
        {
            const std::_Container_base *owner = it.first._Mycont;
            _ReadWriteBarrier();
            if (!owner)
                _invalid_parameter_noinfo();
            void *node = it.first._Mynode();
            _ReadWriteBarrier();
            if (node == reinterpret_cast<void *const *>(owner)[1])
                _invalid_parameter_noinfo();
            entry = reinterpret_cast<const GuiMovieEntry *>(reinterpret_cast<const char *>(node) + 0xC);
        }
        else
        {
            entry = static_cast<const GuiMovieEntry *>(guiMovies.unkC);
        }
        if (entry->safePtr.target)
        {
            reinterpret_cast<GuiMovieSetOps *>(set)->FUN_005293D0(&it);
            movies.push_back(GuiMovieEntry(*entry));
            At(movies, movies.size() - 1).dirty = true;
        }
        guiMovies.Advance(&it);
    }

    unsigned count = movies.size();
    for (unsigned i = 0; i < count; ++i)
        reinterpret_cast<GuiMovieSetOps *>(set)->FUN_0052B440(At(movies, i));
}
