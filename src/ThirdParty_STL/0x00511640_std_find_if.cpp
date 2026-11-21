#include <set>
#include <algorithm>
typedef void (__fastcall *MovieFn)(void*, int);
struct MovieCallback { int unk0; MovieFn fn; };
class GuiMovie { public: char pad0[8]; MovieCallback* cb; };
namespace GUI {
class MovieViewEquals {
public:
    GuiMovie* view;
    ~MovieViewEquals() { if (view) view->cb->fn(view, 0); }
    bool operator()(void* movie);
};
}
typedef std::set<void*> GuiMovieSet;
// FUNCTION: 0x00511640 std::_Find_if
GuiMovieSet::iterator (*force_find)(GuiMovieSet::iterator, GuiMovieSet::iterator, GUI::MovieViewEquals) = &std::_Find_if<GuiMovieSet::iterator, GUI::MovieViewEquals>;
