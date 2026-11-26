#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "gfx/GFxPlayer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"

class GfxTexture;
// the out-of-line Clear(bool) of the synch-safe pointer array (0x004F7F00)
template<> void ECBase::ECDynArray<Multithreading::SynchSafePointer<GfxTexture> >::Clear(bool release);

namespace GUI {
class ScaleformManager {
public:
    int pad0[0x1f4 / 4];
    ECBase::ECDynArray<Multithreading::SynchSafePointer<GfxTexture> > iconAtlasTextures;
    void ClearTextureList1F4();
};
}

class GuiMovie {
public:
    int pad0[0x1c / 4];
    GPtr<GFxMovieView> movieView;
    char pad1[0x29 - 0x20];
    bool outroStarted;
    void RemoveFromRenderer();
};

extern Eclipse::IGraphicsInternal* g_graphics;

namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void SetValue28(const ECBase::ECString* value);
};
extern Attribute g_nullAttribute;

class TokenManager {
public:
    static TokenManager* Get();
    Attribute* Find(const ECBase::ECString& name, int flags);
};
}

class GuiFSCommand {
public:
    static void SetValue(int unused, const char* text);
};

// From src/GUI/0x005182C0_GUI_ScaleformManager_ClearTextureList1F4.cpp
// FUNCTION: 0x005182C0
void GUI::ScaleformManager::ClearTextureList1F4() {
    iconAtlasTextures.Clear(false);
}

// From src/GUI/0x005187F0_GuiMovie_RemoveFromRenderer.cpp
// FUNCTION: 0x005187F0
void GuiMovie::RemoveFromRenderer() {
    outroStarted = false;
    Eclipse::IGraphicsInternal* g = g_graphics;
    if (g) {
        g->RemoveGuiMovie(movieView);
    }
}

// From src/GUI/0x0051BD40_GuiFSCommand_SetValue.cpp
// FUNCTION: 0x0051BD40
void GuiFSCommand::SetValue(int unused, const char* text)
{
    ECBase::ECString s(text);
    unsigned pos = s.find(L' ', 0);
    ECBase::ECString name = s.CheckedSubstring(0, pos);
    ECBase::ECString value = s.CheckedSubstring(pos + 1, -1);
    SmartData::Attribute* attr = SmartData::TokenManager::Get()->Find(name, 0);
    if (attr != 0 && attr != &SmartData::g_nullAttribute)
        attr->SetValue28(&value);
}
