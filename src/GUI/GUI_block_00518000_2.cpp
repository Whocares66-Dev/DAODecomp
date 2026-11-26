#include "GUI/ScaleformAtlas.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"

class Texture;

template<> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;
template<> void std::vector<Multithreading::SynchSafePointer<Texture> >::push_back(const Multithreading::SynchSafePointer<Texture>&);
template<> void ECBase::ECDynArray<Multithreading::SynchSafePointer<Texture> >::Clear(bool release);

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<Texture> Load(const ECBase::ECString& name, int flags, unsigned char allowAsync);
};
}

namespace GUI {
class ScaleformManager {
public:
    int pad0[0xd0 / 4];
    ScaleformAtlas atlas;
    int pad1[(0x1f4 - 0xd0 - 0x68) / 4];
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Texture> > iconAtlasTextures;
    void LoadIconAtlases();
};
}

class MovieView {
public:
    int pad0[2];
    void (__thiscall **cb)(void* self);
    void AddRef() { (**cb)(this); }
};

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    Ptr(const Ptr& o) { if (o.p) o.p->AddRef(); p = o.p; }
    ~Ptr();
};

class GraphicsDevice {
public:
    virtual void v0(); virtual void v4(); virtual void v8(); virtual void vC();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void vB0(); virtual void vB4(); virtual void vB8(); virtual void vBC();
    virtual void vC0(); virtual void vC4(); virtual void vC8();
    virtual void unkCC(Ptr view, int layer, void* p);
};

extern GraphicsDevice* g_graphics;

class GuiMovie {
public:
    int pad0[0x1c / 4];
    Ptr movieView;
    int pad1[2];
    char pad1b;
    bool outroFlag;
    char pad2[2];
    int layer;
    int pad3[(0x9c - 0x30) / 4];
    int unk9C;
    void AddToRenderer();
};

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, void* column);
};
}

class GuiFSCommand {
public:
    static void PlayGUISound(int unused, const char* text);
};

// From src/GUI/0x00518190_GUI_ScaleformManager_LoadIconAtlases.cpp
// FUNCTION: 0x00518190
void GUI::ScaleformManager::LoadIconAtlases() {
    iconAtlasTextures.Clear(false);
    ECBase::ECDynArray<ECBase::ECString>* names = atlas.GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i) {
        if ((*names)[i].Find(L"atl_ico_", 0) == 0) {
            iconAtlasTextures.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}

// From src/GUI/0x005187A0_GuiMovie_AddToRenderer.cpp
// FUNCTION: 0x005187A0
void GuiMovie::AddToRenderer() {
    outroFlag = true;
    GraphicsDevice* g = g_graphics;
    g->unkCC(movieView, layer, &unk9C);
}

// From src/GUI/0x0051BB60_GuiFSCommand_PlayGUISound.cpp
// FUNCTION: 0x0051BB60
void GuiFSCommand::PlayGUISound(int unused, const char* text)
{
    ECBase::ECString full(text);
    unsigned pos = full.find(L' ', 0);
    ECBase::ECString name = full.CheckedSubstring(0, pos);
    int row = ((ECBase::ECString*)&name)->WideToLongSigned();
    ECBase::ECString column = full.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->PlayGUISound(row, &column);
}
