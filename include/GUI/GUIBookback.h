#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "GUI/GUIScene.h"
#include "IGUISystem.h"

class HideBookBackMessage;
class HideBookFrontMessage;
class ShowBookContentsMessage;
class ShowBookFrontMessage;

namespace GUI
{
// Clone (0x007174A0) allocates 0xE0 bytes for GUIScene and two boolean attributes.
class GUIBookback : public GUIScene
{
  public:
    enum
    {
        SceneId = 0x3b
    };

    static GUIBookback *FromSystem(IGUISystem &gui)
    {
        return static_cast<GUIBookback *>(gui.Scene(SceneId));
    }

    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00717210
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x007174A0
    virtual void RegisterClass();                // override slot 2, 0x00717560
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00717530
    virtual ~GUIBookback();                      // 0x00717150 (slot 4 deleting destructor 0x00717510)
    virtual void OnShow();                       // override slot 5, 0x007169D0
    virtual void Close();                        // override slot 6, 0x00717090
    // The secondary tables reach the deleting destructor through adjustors at
    // 0x00717200 (+0x08), 0x007171E0 (+0x1C) and 0x007171F0 (+0x20).
    GUIBookback(const GUIBookback &other); // 0x00717240
    GUIBookback();                         // 0x007178B0
    void SetShowBlack(bool show);          // 0x00716A00
    void SetShowContents(bool show);       // 0x00716A20

    SmartData::Attribute<bool> showContents; // +0xC0
    SmartData::Attribute<bool> showBlack;    // +0xD0

    bool HandleMessage(const ::HideBookBackMessage &message);
    bool HandleMessage(const ::HideBookFrontMessage &message);
    bool HandleMessage(const ::ShowBookContentsMessage &message);
    bool HandleMessage(const ::ShowBookFrontMessage &message);
};
} // namespace GUI
