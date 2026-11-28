#include "WStringMap.h"
#include "gfx/GFxPlayer.h"

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int unk0;
    T *first;
    T *last;
    int unkC;
    T *Back();
    int Size() const
    {
        return first == 0 ? 0 : ((char *)last - (char *)first) >> 2;
    }
    void PopBack()
    {
        if (Size() != 0)
        {
            last = last - 1;
        }
    }
};
} // namespace ECBase

namespace GUI
{
class DragonAgeGUISystem
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    virtual bool Initialize(void *arg);
    virtual void vf18();
    virtual void Shutdown();
    virtual void Update();
    virtual void CacheInGameScenes();
    virtual void Unload();
    virtual void SetGuiVisible();
    virtual void SceneIdByName();
    virtual void ShowScene(unsigned int sceneId);
    virtual bool CloseScene(int sceneId);
    char pad0[0x1e0];
    ECBase::ECDynArray<unsigned int> fullScreenIds;

    void PopFullScreen();
};
} // namespace GUI

namespace SmartData
{
template <class T> class Attribute
{
  public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void SetValue(T value);
    int unk[4];
};
} // namespace SmartData

namespace GUI
{
class GUIScene
{
  public:
    void OnShow();
    int pad0[0x2F]; // 0x00..0xBB
    bool shown;     // 0xBC
};

class GUIBookback : public GUI::GUIScene
{
  public:
    void OnShow();
    SmartData::Attribute<bool> attr0C0;
};
} // namespace GUI

// From src/GUI/0x00515CE0_GuiMovieDefCache_GuiMovieDefCache.cpp
// FUNCTION: 0x00515CE0
template <class T> WStringMap<T>::WStringMap(T defaultValue)
{
    this->defaultValue = defaultValue;
}

template WStringMap<GPtr<GFxMovieDef> >::WStringMap(GPtr<GFxMovieDef>);

// From src/GUI/0x0060F1E0_GUI_DragonAgeGUISystem_PopFullScreen.cpp
// FUNCTION: 0x0060F1E0
void GUI::DragonAgeGUISystem::PopFullScreen()
{
    if (fullScreenIds.Size() != 0)
    {
        void **vt = *(void ***)this;
        ((void(__thiscall *)(void *, unsigned int))vt[14])(this, *fullScreenIds.Back());
        fullScreenIds.PopBack();
    }
}

// From src/GUI/0x007169D0_GUI_GUIBookback_OnShow.cpp
// FUNCTION: 0x007169D0
void GUI::GUIBookback::OnShow()
{
    if (!shown)
    {
        GUIScene::OnShow();
        attr0C0.SetValue(false);
    }
}
