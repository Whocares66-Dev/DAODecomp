#include "GuiMovieSet.h"  // verified class header (tools/adopt.py)
class MovieView {
public:
    int pad0[2];
    void (__thiscall **cb)(void*);
};
struct Ptr {
    MovieView* p;
    __forceinline explicit Ptr(GuiMovie* const& movie);
    ~Ptr() { if(p) { void** vt=*(void***)((char*)p+8); ((void (__fastcall*)(void*,int))vt[1])(p,0); } }
};
// Bind the movie operations omitted from GuiMovieSet.h to their member symbols.
struct MovieOperations : GuiMovie {
    void FUN_0051ADA0(float, float, bool);  // GuiMovie::Step
    void FUN_0051A2F0();                   // GuiMovie::Reset
    Ptr FUN_00510FA0();                    // GuiMovie::GetMovieView
};
#pragma comment(linker, "/alternatename:?FUN_0051ADA0@MovieOperations@@QAEXMM_N@Z=?Step@GuiMovie@@QAEXMM_N@Z")
#pragma comment(linker, "/alternatename:?FUN_0051A2F0@MovieOperations@@QAEXXZ=?Reset@GuiMovie@@QAEXXZ")
#pragma comment(linker, "/alternatename:?FUN_00510FA0@MovieOperations@@QAE?AUPtr@@XZ=?GetMovieView@GuiMovie@@QAE?AUPtr@@XZ")

__forceinline Ptr::Ptr(GuiMovie* const& movie) {
    Ptr temp = static_cast<MovieOperations*>(movie)->FUN_00510FA0();
    if (temp.p) (**temp.p->cb)(temp.p);
    p = temp.p;
}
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
        static_cast<MovieOperations*>(*unshown.GetOrDefault(i))->FUN_0051ADA0(0.0f,0.0f,false);
        ++i;
    }
    for(i=0; i<unshown.size(); ++i) {
        static_cast<MovieOperations*>(*unshown.GetOrDefault(i))->FUN_0051A2F0();
        PairIB found = movies.Find(reinterpret_cast<const ViewRef&>(Ptr(*unshown.GetOrDefault(i))));
        ((std::set<GuiMovie*>*)&movies)->FUN_00824B30(&found);
        hoveredMovies.RemoveValue(*unshown.GetOrDefault(i));
        draggedMovies.RemoveValue(*unshown.GetOrDefault(i));
        if(pressedMovie == *unshown.GetOrDefault(i)) pressedMovie=0;
        delete *unshown.GetOrDefault(i);
    }
}
