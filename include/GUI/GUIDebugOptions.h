#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIDebugOptions. Drafted by tools/gen_headers.py from the matched files; offsets checked below.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 7 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages { class ClassInfo; }
class TestMessage;

namespace GUI {
class GUIDebugOptions : public GUI::GUIScene {
public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo* (*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0072AB50
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x0072AE90
    virtual int RegisterClass();  // override slot 2, 0x0072ABE0
    virtual void RegisterMessageHandlers();  // override slot 3, 0x0072A9F0
    virtual ~GUIDebugOptions();  // override slot 4, 0x0072AC30
    virtual void OnShow();  // override slot 5, 0x0072A5C0
    virtual void Close();  // override slot 6, 0x0072A470
    GUIDebugOptions(const GUI::GUIDebugOptions& other);  // 0x0072AD50
    GUIDebugOptions();  // 0x0072AFC0
    void RegisterHandler_TestMessage();  // 0x0072A970


    char pad_00C0[0xC8];  // +0xC0 to the end, nothing proves a field

    // Overloads the handler templates are named by (Messages/Private/MemberFunctionMessageHandler.h); the
    // registrations in the sources use the library-named HandleMessage_<Message> members.
public:
    bool HandleMessage(const ::TestMessage& message);
};
}
// size check left out: sizeof(GUI::GUIDebugOptions) is 192 here, the exe has 0x1
typedef char GUIDebugOptions_size_check[sizeof(GUI::GUIDebugOptions) == 0x188 ? 1 : -1];
