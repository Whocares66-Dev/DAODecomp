#include <Messages/MessageReceiver.h>

#include "ECBase/ECString.h"
#include "gfx/GFxPlayer.h"
#include "gfx/GFxMovieDef.h"

#include <GuiMovieSet.h>
#include "DefaultSet.h"
#include "GuiMovie.h"

static __forceinline void InsertMovie(GuiMovieSet& movies, GuiMovie* movie) {
    reinterpret_cast<DefaultSet<GuiMovie*>&>(movies).Insert(&movie);
}

namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    char pad8[0x70 - 8];
    GuiMovieSet movies;
    GuiMovie* FindMovie(const ECBase::ECString& name);
    GPtr<GFxMovieView> CreateMovieView(const ECBase::ECString& name);
    static int* MouseToViewport(int*);
    void OpenMovie(int sceneId, const ECBase::ECString& name, int layer, unsigned int flags);
};
}

// FUNCTION: 0x00514B10
void GUI::ScaleformManager::OpenMovie(int sceneId, const ECBase::ECString& name, int layer, unsigned int flags) {
    GuiMovie* movie = FindMovie(name);
    if (!movie) {
        GPtr<GFxMovieView> view = CreateMovieView(name);
        if (view.GetPtr()) {
            GuiMovie* created = new GuiMovie(
                name, view, sceneId, static_cast<int>(view->GetMovieDef()->GetWidth()),
                static_cast<int>(view->GetMovieDef()->GetHeight()), flags);
            if (created)
                movie = created;
            else
                movie = 0;
            created->layer = layer;
            InsertMovie(movies, movie);
        }
    }
    if (movie) {
        movie->SetActive(true);
        movie->Rewind();
        int point[2];
        MouseToViewport(point);
        movie->SendMouseMove(point, true);
    }
}
