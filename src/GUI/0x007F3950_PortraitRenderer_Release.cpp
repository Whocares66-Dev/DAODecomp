// Candidate for 0x007F3950 PortraitRenderer::Release.

// Use the verified string representation with the out-of-line constructors below.
#define wstring SceneWString
#include "Graphics/ISceneInstance.h"
#undef wstring
namespace std {
class wstring : public SceneWString {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Renderer {
class Renderer {
public:
    static void Destroy(void* obj);
};
}

namespace Graphics {
class GraphicsDriver;
GraphicsDriver* __cdecl GetSubmitDriver();

class GraphicsDriver {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void DestroyViewport(int id);
};

}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13();
    virtual void DestroyScene(void* scene);
    void RemoveOffscreenScene(void* scene);
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

class CCObject {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65();
    virtual void ResetVisualState();
    unsigned char HasAnimationModel();
};

namespace ECBase { class ECString; }
template<class T> class Attribute {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void NotifyObservers(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(std::wstring* out);
};

class CCCreature : public CCObject {
public:
    char pad0[0x4BC];
    Attribute<ECBase::ECString> portrait;
    char pad1[0x85C];
};

class PortraitRenderer {
public:
    void Release();
    char pad0[8];
    int unk8;
    int unkC;
    Graphics::IBaseObject* unk10;
    Graphics::IBaseObject* unk14;
    Graphics::ISceneInstance* unk18;
    Renderer::Renderer* unk1C;
    CCCreature creature;
    CCCreature* sourceCreature;
};

extern const wchar_t DAT_00adef14[];

// FUNCTION: 0x007F3950
void PortraitRenderer::Release()
{
    if (creature.HasAnimationModel())
        creature.ResetVisualState();
    if (unk1C != 0) {
        Renderer::Renderer::Destroy(unk1C);
        unk1C = 0;
    }
    if (unk14 != 0) {
        if (unk18 != 0)
            unk18->RemoveObject(unk14, false);
        if (unk14 != 0)
            delete unk14;
        unk14 = 0;
    }
    if (unk10 != 0) {
        Graphics::ISceneInstance* b = unk18;
        if (b != 0)
            b->RemoveObject(unk10, false);
        if (unk10 != 0)
            delete unk10;
        unk10 = 0;
    }
    if (unk18 != 0) {
        if (g_graphics != 0) {
            g_graphics->RemoveOffscreenScene(unk18);
            if (g_graphics != 0)
                g_graphics->DestroyScene(unk18);
        }
        unk18 = 0;
    }
    {
        std::wstring s(L"");
        sourceCreature->portrait.vf21(&s);
    }
    sourceCreature->portrait.NotifyObservers();
    unkC = 0;
    if (unk8 != 0) {
        Graphics::GetSubmitDriver()->DestroyViewport(unk8);
        unk8 = 0;
    }
}



