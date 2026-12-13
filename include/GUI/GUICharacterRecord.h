#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "GUI/GUIScene.h"
#include "Game/ScriptConstants.h"
#include "IGUISystem.h"
namespace GUI
{
class GUIPaperdoll;

class GUICharacterRecord : public GUI::GUIScene
{
  public:
    static GUICharacterRecord *FromSystem(IGUISystem &gui)
    {
        return static_cast<GUICharacterRecord *>(gui.Scene(ScriptConst::GUI_CHARACTER_RECORD));
    }

    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0073C110
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0073C3B0
    virtual void RegisterClass()             // override slot 2, 0x0073C140
    {
        if (StaticClassInfo()->id == -1)
        {
            if (GUIScene::StaticClassInfo()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUICharacterRecord();                                // override slot 4, 0x0073C420
    virtual void OnShow();                                        // override slot 5, 0x0073C1D0
    virtual void Close();                                         // override slot 6, 0x0073BF30
    void ForScript_SetGameCompletionPercentage(float percentage); // 0x0073BF80
    GUICharacterRecord();                                         // 0x0073C440
    void UpdatePaperdoll(float dt);                               // 0x0073BF60

    GUIPaperdoll *paperdoll;          // +0xC0
    SmartData::Attribute<float> attr; // +0xC4
};
} // namespace GUI
