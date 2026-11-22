#include <Messages/MessageReceiver.h>

namespace ECBase { class ECString; }
class GFxMovieView;

struct RefVtable {
    void (__thiscall *AddRef)(GFxMovieView*);
    void (__fastcall *Release)(GFxMovieView*, int);
};

class GFxMovieDef {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual float GetWidth();
    virtual float GetHeight();
};

class GFxMovieView {
public:
    virtual void vf00();
    virtual GFxMovieDef* GetMovieDef();
    int unk4;
    RefVtable* refs;
};

template<class T>
class GPtr {
public:
    T* p;

    GPtr(const GPtr& other) {
        if (other.p)
            other.p->refs->AddRef(other.p);
        p = other.p;
    }

    ~GPtr() {
        if (p)
            p->refs->Release(p, 0);
    }

    __forceinline T* operator->() const { return p; }
};

#include <GuiMovieSet.h>

static __forceinline void InsertMovie(GuiMovieSet& movies, GuiMovie* movie) {
    movies.Insert(&movie);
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
        if (view.p) {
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
