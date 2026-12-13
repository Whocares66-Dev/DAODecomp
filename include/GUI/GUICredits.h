#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include "IGUISystem.h"

namespace GUI
{
class GUICredits : public GUI::GUIScene
{
  public:
    enum
    {
        SceneId = 0x3e
    };

    static GUICredits *FromSystem(IGUISystem &gui)
    {
        return static_cast<GUICredits *>(gui.Scene(SceneId));
    }

    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0071F790
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0071F8F0
    virtual void RegisterClass()             // override slot 2, 0x0071F7C0
    {
        if (StaticClassInfo()->id == -1)
        {
            if (GUIScene::StaticClassInfo()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUICredits();                                // override slot 4, 0x0071F960
    virtual void OnShow();                                // override slot 5, 0x0071FBC0
    virtual void Close();                                 // override slot 6, 0x0071F620
    unsigned CountNewlines(const ECBase::ECString *text); // 0x0071F8B0
    GUICredits();                                         // 0x0071F980

    SmartData::Attribute<ECBase::ECString> creditsText; // +0xC0
    SmartData::Attribute<unsigned int> creditsNewlines; // +0xE8
    ECBase::ECString credits; // +0xF8 (assigned with ECString::operator= 0x004C2AB0 in 0x005DD310)
};
} // namespace GUI
