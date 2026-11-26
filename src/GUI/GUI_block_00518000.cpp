#include "GUI/ScaleformAtlas.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"

class Texture;

template<> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;
template<> void std::vector<Multithreading::SynchSafePointer<Texture> >::push_back(const Multithreading::SynchSafePointer<Texture>&);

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
    int pad1[(0x1e4 - 0xd0 - 0x68) / 4];
    std::vector<Multithreading::SynchSafePointer<Texture> > sharedAtlasTextures;
    void PreloadSharedAtlases();
};
}

class GuiMovie {
public:
    char pad0[0x34];
    int unk34;
    bool IsHoldingButton() const;
};

class GuiSystem {
public:
    virtual void unkSlot00();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual void unkSlot09();
    virtual void unkSlot0A();
    virtual void unkSlot0B();
    virtual void unkSlot0C();
    virtual void unkSlot0D();
    virtual void unkSlot0E();
    virtual void unkSlot0F();
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void HideScene(const ECBase::ECString& name);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GuiFSCommand {
public:
    static void HideGuiScene(int unused, const char* name);
};

// From src/GUI/0x00518060_GUI_ScaleformManager_PreloadSharedAtlases.cpp
// FUNCTION: 0x00518060
void GUI::ScaleformManager::PreloadSharedAtlases() {
    ECBase::ECDynArray<ECBase::ECString>* names = atlas.GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i) {
        if ((*names)[i].Find(L"_shared_", 0) != -1) {
            sharedAtlasTextures.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}

// From src/GUI/0x00518510_GuiMovie_IsHoldingButton.cpp
// FUNCTION: 0x00518510
bool GuiMovie::IsHoldingButton() const {
    return unk34 != 0;
}

// From src/GUI/0x0051B840_GuiFSCommand_HideGuiScene.cpp
// FUNCTION: 0x0051B840
void GuiFSCommand::HideGuiScene(int unused, const char* name)
{
    ECBase::ECString label(name);
    g_clientExoApp->guiSystem->HideScene(label);
}
