#include <set>
#include <intrin.h>
// best attempt, score 207 (0 = match), GPT-6.1 Terra (Codex): Best score 207, first real difference +0x66 and loop register allocation and entry addressing around +0x70-0xc4, with differing loop condition at +0x14d. Tried volatile iterator loads (improved 236 to 217), volatile attribute (211), deriving entry from attribute address (207), iterator copies, loop conditions, signedness, declaration order, and register hints. Suspect iterator accessor shape and live ranges control cmp al, bl and ebp/esi assignment.
namespace Renderer {
class RenderTarget {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void EndTarget();
    virtual void slot5();
    virtual void BeginTarget();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
};
void __cdecl SetRenderTarget(void* view, unsigned int slot);
}

namespace SmartData {
class Holder {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual Renderer::RenderTarget* GetTarget();
};
class Attribute {
public:
    Holder* Get();
};
}

class Stub {
public:
    void* GetDword_0x0();
};

class GFxMovieView {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual bool IsReady();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void Refresh();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual bool SetPlaying(bool on);
};

namespace Graphics { class GraphicsDriver {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11(int a);
    virtual void Clear(float r, float g, float b, float a);
    virtual void slot13();
    virtual void slot14(int a);
}; }

namespace Renderer { class ScaleformRenderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void BeginFrame();
    char pad0[0x3fc - 4];
    unsigned char unk3FC;
}; }

struct GuiMovieEntry {
    GFxMovieView* obj;
    char pad1[4];
    void* attr;
    int attr2;
    unsigned char flag;
};
struct MovieIter {
    std::set<GuiMovieEntry>::const_iterator position;
    bool valid;
    MovieIter():valid(false) {}
    __forceinline bool Valid() const { bool v=static_cast<const volatile bool&>(valid); _ReadWriteBarrier(); return v; }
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
    __forceinline const GuiMovieEntry& ValueOrDefault(const MovieIter& it, bool ok) const { return ok ? *it.position : *defaultValue; }
    __forceinline bool First(MovieIter& it) { Begin(&it); return it.Valid(); }
    __forceinline bool Next(MovieIter& it) { Advance(&it); return it.Valid(); }
};
template<class T> __declspec(noinline) const T& DefaultSet<T>::Begin(MovieIter* it)
{
    if(tree.empty()) { it->valid=false; return *defaultValue; }
    it->position=tree.begin(); it->valid=true; return *it->position;
}
__declspec(noinline) const GuiMovieEntry& GuiMovieSet::Advance(MovieIter* it)
{
    if(it->valid) {
        if(++it->position != tree.end()) return *it->position;
        it->valid=false;
    }
    return *defaultValue;
}
void __cdecl _invalid_parameter_noinfo();

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xbc];
    Graphics::GraphicsDriver* renderThreadDriver;
    char pad1[0xf0 - 0xc0];
    Renderer::ScaleformRenderer* fieldF0;
    GuiMovieSet movies;
    char pad104[0x50];
    unsigned char hideInterface;

    void DisplayMovies();
};
}

// FUNCTION: 0x00528640
void Eclipse::IGraphicsInternal::DisplayMovies()
{
    static unsigned char s_suppressMovies;
    if (fieldF0 != 0 && hideInterface == 0 && s_suppressMovies == 0)
    {
        _ReadWriteBarrier();
        fieldF0->unk3FC = 0;
        fieldF0->BeginFrame();
        MovieIter it;
        
        for(bool ok=movies.First(it); ok; ok=movies.Next(it))
        {
            const GuiMovieEntry* e = &movies.ValueOrDefault(it,ok);
            const void* attr=&e->attr;
            if (e->attr != 0 && e->obj->IsReady() && (e->obj->SetPlaying(true) || e->flag != 0))
            {
                void* h = ((Stub*)attr)->GetDword_0x0();
                SmartData::Holder* hd = ((SmartData::Attribute*)h)->Get();
                Renderer::RenderTarget* target = hd->GetTarget();
                Renderer::SetRenderTarget(target, 0);
                renderThreadDriver->Clear(0.0f, 0.0f, 0.0f, 0.0f);
                renderThreadDriver->slot14(0);
                renderThreadDriver->slot11(5);
                e->obj->Refresh();
                target->BeginTarget();
                target->EndTarget();
            }
        }
    }
}



