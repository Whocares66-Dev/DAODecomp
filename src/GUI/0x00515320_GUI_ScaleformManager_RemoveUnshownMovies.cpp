#include "GuiMovieSet.h"  // verified class header (tools/adopt.py)
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"

// The view the movie holds, counted once more for GuiMovieSet::Find's argument (the holder is the view's reference).
struct Ptr {
    GFxMovieView* p;
    __forceinline explicit Ptr(GuiMovie* const& movie) {
        GPtr<GFxMovieView> temp = movie->GetMovieView();
        if (temp.GetPtr()) temp->AddRef();
        p = temp.GetPtr();
    }
    __forceinline ~Ptr() { if (p) p->Release(); }
};
#include "ECBase/ECDynArray.h"
namespace std {
template<class T> class set {
public:
    PairIB FUN_00824B30(PairIB* p);
};
}
namespace GUI {
class ScaleformManager {
public:
    int pad0[0x70/4];
    GuiMovieSet movies;
    ECBase::ECDynArray<GuiMovie*> hoveredMovies;
    ECBase::ECDynArray<GuiMovie*> draggedMovies;
    GuiMovie* pressedMovie;
    void CollectUnshownMovies(ECBase::ECDynArray<GuiMovie*>* out);
    void RemoveUnshownMovies();
};
}
// FUNCTION: 0x00515320
void GUI::ScaleformManager::RemoveUnshownMovies() {
    ECBase::ECDynArray<GuiMovie*> unshown(0);
    CollectUnshownMovies(&unshown);
    unsigned i=0;
    while(i<unshown.size()) {
        (*unshown.GetOrDefault(i))->Step(0.0f,0.0f,false);
        ++i;
    }
    for(i=0; i<unshown.size(); ++i) {
        (*unshown.GetOrDefault(i))->Reset();
        PairIB found = movies.Find(reinterpret_cast<const ViewRef&>(Ptr(*unshown.GetOrDefault(i))));
        ((std::set<GuiMovie*>*)&movies)->FUN_00824B30(&found);
        hoveredMovies.RemoveValue(*unshown.GetOrDefault(i));
        draggedMovies.RemoveValue(*unshown.GetOrDefault(i));
        if(pressedMovie == *unshown.GetOrDefault(i)) pressedMovie=0;
        delete *unshown.GetOrDefault(i);
    }
}
