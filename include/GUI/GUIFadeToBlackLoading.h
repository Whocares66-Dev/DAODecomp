#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIFadeToBlackLoading. Drafted by tools/gen_headers.py from the matched
// files; offsets checked below. sizeof 0xC4 (structs.csv / matched files), 0
// virtual slots own, 6 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class FadeCompleteMessage;

namespace GUI
{
class GUIFadeToBlackLoading : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00728410
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00728960
    virtual void RegisterClass();                // override slot 2, 0x00728DC0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00728DB0
    virtual ~GUIFadeToBlackLoading();            // override slot 4, 0x00728440
    virtual void OnShow();                       // override slot 5, 0x007281C0
    GUIFadeToBlackLoading();                     // 0x00728ED0
    GUIFadeToBlackLoading(const GUIFadeToBlackLoading &other) : GUIScene(other)
    {
        fadeComplete = other.fadeComplete;
    }
    bool HandleMessage_FadeCompleteMessage(const ::FadeCompleteMessage &message); // 0x007281B0
    void RegisterHandler_FadeCompleteMessage();                                   // 0x007287C0

    bool fadeComplete;  // +0xC0
    char pad_00C1[0x3]; // +0xC1 to the end, nothing proves a field

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::FadeCompleteMessage &message);
};
} // namespace GUI
typedef char
    GUI__GUIFadeToBlackLoading_off_fadeComplete[offsetof(GUI::GUIFadeToBlackLoading, fadeComplete) == 0xC0 ? 1 : -1];
typedef char GUI__GUIFadeToBlackLoading_size[sizeof(GUI::GUIFadeToBlackLoading) == 0xC4 ? 1 : -1];
typedef char GUIFadeToBlackLoading_size_check[sizeof(GUI::GUIFadeToBlackLoading) == 0xC4 ? 1 : -1];
