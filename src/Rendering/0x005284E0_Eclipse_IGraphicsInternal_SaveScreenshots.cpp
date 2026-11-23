#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <xmmintrin.h>
// The scene header supplies its own container declarations.
#include <utility>
namespace SceneContainers { using ::std::pair; }
#define std SceneContainers
#include "Graphics/ISceneInstance.h"
#undef std
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x005284E0 Eclipse::IGraphicsInternal::SaveScreenshots.

struct Quad {
    int a, b, c, d;
};

namespace Renderer { class Renderer; }
namespace Graphics {
class GraphicsDriver {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63();
    virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void s68(); virtual void s69(); virtual void s70(); virtual void s71();
    virtual void s72(); virtual void s73(); virtual void s74(); virtual void s75();
    virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79();
    virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83();
    virtual void SaveToFile(void* a, ECBase::ECString* path, int target, int flags, struct Quad q, int b, int c);
};
GraphicsDriver* __cdecl GetCurrentDriver();
}

namespace Renderer {
class Renderer {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10();
    virtual void* Get();
    void SaveQueuedScreenshots();
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void SaveScreenshots();

    char pad0[0x58];
    Renderer::Renderer* renderer;      // 0x5C
    int unk60;
    ECBase::ECDynArray<Graphics::ISceneInstance*> offscreenScenes;
    char pad2[0x94 - 0x74];
    std::wstring screenshotSequence;
    int screenshotSequenceFrame;       // 0xB0
    Graphics::GraphicsDriver* directDriver;                     // 0xB4
};
}

#pragma strict_gs_check(on)
// FUNCTION: 0x005284E0
void Eclipse::IGraphicsInternal::SaveScreenshots()
{
    if (renderer != 0 && directDriver != 0) {
        renderer->SaveQueuedScreenshots();
        for (unsigned i = 0; i < offscreenScenes.size(); ++i) {
            Graphics::ISceneInstance* scene = offscreenScenes.At(i);
            if (scene != 0) {
                Renderer::Renderer* r = (Renderer::Renderer*)scene->offscreenTarget;
                if (r != 0) r->SaveQueuedScreenshots();
            }
        }
        if (screenshotSequence.length() > 0) {
            ECBase::ECString name;
            const wchar_t* src = screenshotSequence.c_str();
            ECBase::ECString::Format(&name, (unsigned short*)L"%ls%05i.tga", src, screenshotSequenceFrame);
            screenshotSequenceFrame = screenshotSequenceFrame + 1;
            Graphics::GraphicsDriver* drv = Graphics::GetCurrentDriver();
            Quad q;
            q.a = 0; q.b = 0; q.c = 0; q.d = 0;
            drv->SaveToFile(renderer->Get(), &name, 1, 0, q, 0, 0);
        }
    }
}



