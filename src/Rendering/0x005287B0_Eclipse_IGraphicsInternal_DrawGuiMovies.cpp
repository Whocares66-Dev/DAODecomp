#include <set>
#include <intrin.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28();
    virtual void Clear(int v);
    virtual void vf30(); virtual void vf34();
    virtual void SetClearStencil(int v);
};
GraphicsDriver* __cdecl GetCurrentDriver();
}

class GFxMovieView {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20();
    virtual bool vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34();
    virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44();
    virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54();
    virtual void vf58(); virtual void vf5C(); virtual void vf60(); virtual void vf64();
    virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
};

template<class T> struct GPtr {
    T* pObject;
    __forceinline T* operator->() const { return pObject; }
};
namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* object;
    int unk4;
    int unk8;
    __forceinline operator bool() const { return object != 0; }
};
}
struct GuiMovieEntry {
    GuiMovieEntry(const GuiMovieEntry&);
    ~GuiMovieEntry();
    GPtr<GFxMovieView> first;
    int unk4;
    Multithreading::SynchSafePointer<int> safePtr;
    __forceinline bool IsVisible() const { return first->vf24(); }
};
struct MovieIter {
    typedef std::set<GuiMovieEntry>::const_iterator Position;
    Position position;
    bool ok;
    MovieIter() : ok(false) {}
    __forceinline bool Valid() const
    {
        bool valid = static_cast<const volatile bool&>(ok);
        _ReadWriteBarrier();
        return valid;
    }
    __forceinline const GuiMovieEntry& operator*() const { return *position; }
};

template<class T> class DefaultSet {
public:
    std::set<T> tree;
    T* defaultValue;
    const T& Begin(MovieIter* it);
};
class GuiMovieSet : public DefaultSet<GuiMovieEntry> {
public:
    const GuiMovieEntry& Advance(MovieIter* it);
    __forceinline const GuiMovieEntry& ValueOrDefault(const MovieIter& it, bool valid) const
    {
        return valid ? *it : *defaultValue;
    }
    __forceinline bool First(MovieIter& it)
    {
        Begin(&it);
        return it.Valid();
    }
    __forceinline bool Next(MovieIter& it)
    {
        Advance(&it);
        return it.Valid();
    }
};
template<class T>
__declspec(noinline) const T& DefaultSet<T>::Begin(MovieIter* it)
{
    if (tree.empty()) {
        it->ok = false;
        return *defaultValue;
    }
    it->position = tree.begin();
    it->ok = true;
    return *it->position;
}
__declspec(noinline) const GuiMovieEntry& GuiMovieSet::Advance(MovieIter* it)
{
    if (it->ok) {
        if (++it->position != tree.end())
            return *it->position;
        it->ok = false;
    }
    return *defaultValue;
}
namespace Renderer {
class ScaleformRenderer {
public:
    char pad0[0x3fc];
    unsigned char unk3FC;
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void EnableGameRendering();
    char pad4[0xec];
    Renderer::ScaleformRenderer* fieldF0;
    GuiMovieSet guiMovies;
    char pad104[0x50];
    unsigned char hideInterface;   // at 0x154
    bool DrawGuiMovies();
    void DrawMixGui(const void* arg);
    __forceinline void DrawGuiMovie(const GuiMovieEntry& s)
    {
        if (s.IsVisible()) {
            if (s.safePtr != 0)
                DrawMixGui(&s.safePtr);
            else
                s.first->vf7C();
        }
    }
};
}

// FUNCTION: 0x005287B0
bool Eclipse::IGraphicsInternal::DrawGuiMovies()
{
    if (hideInterface)
        return true;
    if (fieldF0 == 0)
        return true;
    Graphics::GraphicsDriver* driver = Graphics::GetCurrentDriver();
    driver->SetClearStencil(0);
    driver->Clear(4);
    Renderer::ScaleformRenderer* renderer = fieldF0;
    renderer->unk3FC = 1;
    MovieIter it;
    for (bool ok = guiMovies.First(it); ok; ok = guiMovies.Next(it)) {
        DrawGuiMovie(guiMovies.ValueOrDefault(it, ok));
    }
    return true;
}
