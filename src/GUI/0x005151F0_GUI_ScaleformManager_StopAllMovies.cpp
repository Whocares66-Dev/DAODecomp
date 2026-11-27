#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "GuiMovieSet.h"
#include "DefaultSet.h"
#include "ECBase/ECDynArray.h"

template<> inline __declspec(noinline) std::pair<std::set<GuiMovie*>::const_iterator, bool>::pair()
    : first(), second() {}

static __forceinline GuiMovie* const& CurrentMovie(const DefaultSet<GuiMovie*>& s, const DefaultSet<GuiMovie*>::Iterator& it) {
    if (it.second) {
        return *it.first;
    }
    return *s.defaultValue;
}

// FUNCTION: 0x005151F0
void GUI::ScaleformManager::StopAllMovies() {
    DefaultSet<GuiMovie*>::Iterator it;
    DefaultSet<GuiMovie*>& movieSet = *reinterpret_cast<DefaultSet<GuiMovie*>*>(&movies);
    movieSet.Begin(it);
    while (it.second) {
        GuiMovie* movie = CurrentMovie(movieSet, it);
        movie->FinishSceneFromGame();
        movie->Reset();
        movieSet.Next(it);
    }
    reinterpret_cast<GuiMovieSet*>(&movies)->DeleteAll();
    reinterpret_cast<ECBase::ECDynArray<GuiMovie*>*>(&hoveredMovies)->Clear(false);
    reinterpret_cast<ECBase::ECDynArray<GuiMovie*>*>(&draggedMovies)->Clear(false);
    pressedMovie = 0;
}
