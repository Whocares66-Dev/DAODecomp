#include "CharGenStartAppearanceSceneMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenStartAppearanceSceneMessage::s_classInfo = {-1, 0};
int CharGenStartAppearanceSceneMessage::GetType::s_guard;

// From src/Messaging/0x00734E10_CharGenStartAppearanceSceneMessage_GetType.cpp
// FUNCTION: 0x00734E10
void *CharGenStartAppearanceSceneMessage::GetType()
{
    if ((CharGenStartAppearanceSceneMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartAppearanceSceneMessage::GetType::s_guard = CharGenStartAppearanceSceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734E50_CharGenStartAppearanceSceneMessage_InitType.cpp
// FUNCTION: 0x00734E50
void CharGenStartAppearanceSceneMessage::InitType()
{
    if ((CharGenStartAppearanceSceneMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartAppearanceSceneMessage::GetType::s_guard = CharGenStartAppearanceSceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00734EB0_CharGenStartAppearanceSceneMessage_GetName.cpp
// FUNCTION: 0x00734EB0
void *CharGenStartAppearanceSceneMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenStartAppearanceSceneMessage");
    return &s_name;
}

// From src/Messaging/0x00735E10_CharGenStartAppearanceSceneMessage_Create.cpp
// FUNCTION: 0x00735E10
void *CharGenStartAppearanceSceneMessage::Create(void)
{
    return new CharGenStartAppearanceSceneMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenStartAppearanceSceneMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartAppearanceSceneMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartAppearanceSceneMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenStartAppearanceSceneMessage::vf20(int, int, int, int)
{
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x007738C0
void CharGenStartAppearanceSceneMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&initializeDefaultAppearance);
    input->ReadUInt32(&skipDefaultAppearance);
}
