#include "PCH/GUIPCH.h"
#include "GUI/GUIItemExamine.h"
#include "CClientExoApp.h"
#include "GUI/DragonAgeGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/DataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ShowItemExamineMessage.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo ShowItemExamineMessage::s_classInfo = {-1, 0};

Messages::ClassInfo GUI::GUIItemExamine::s_classInfo = {-1, 0};

extern template SmartData::Attribute<ECBase::ECString>::~Attribute();
extern template SmartData::Attribute<ECBase::ECString>::Attribute(const SmartData::Attribute<ECBase::ECString> &);
extern template SmartData::Attribute<bool>::~Attribute();
extern template SmartData::Attribute<bool>::Attribute(const SmartData::Attribute<bool> &);

// FUNCTION: 0x0071FD60
ShowItemExamineMessage::ShowItemExamineMessage()
{
    rightSide = false;
    checkRequirements = false;
}

// FUNCTION: 0x0071FDC0
ShowItemExamineMessage::ShowItemExamineMessage(const ShowItemExamineMessage &other)
    : Messages::Message(other), name(other.name)
{
    rightSide = other.rightSide;
    checkRequirements = other.checkRequirements;
}

// FUNCTION: 0x0071FE30
Messages::Message *ShowItemExamineMessage::Create()
{
    return new ShowItemExamineMessage();
}

// FUNCTION: 0x0071FEA0
Messages::ClassInfo *ShowItemExamineMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x0071FED0
Messages::Message *ShowItemExamineMessage::Clone()
{
    return new ShowItemExamineMessage(*this);
}

// FUNCTION: 0x0071FF40
void ShowItemExamineMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x0071FF60
void ShowItemExamineMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&this->name);
    stream->ReadBool(&this->rightSide);
    stream->ReadBool(&this->checkRequirements);
}

// FUNCTION: 0x0071FFA0
ECBase::ECString *ShowItemExamineMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowItemExamineMessage");
    return &s_name;
}

namespace GUI
{
// FUNCTION: 0x00720010
bool GUIItemExamine::HandleMessage(const ShowItemExamineMessage &message)
{
    itemToken.Set(message.name);
    rightSide.Set(message.rightSide);
    checkRequirements.Set(message.checkRequirements);
    DragonAgeGUISystem *guiSystem = DragonAgeGUISystem::FromClient(*g_clientExoApp);
    if (guiSystem)
    {
        guiSystem->ShowAndPushScene(SceneId);
    }
    return true;
}

// FUNCTION: 0x00720080
GUIItemExamine::~GUIItemExamine()
{
}

// FUNCTION: 0x00720120 [thunk]:GUI::GUIItemExamine::`vector deleting destructor'
// FUNCTION: 0x00720130 [thunk]:GUI::GUIItemExamine::`vector deleting destructor'
// FUNCTION: 0x00720140 [thunk]:GUI::GUIItemExamine::`vector deleting destructor'

// FUNCTION: 0x00720150
Messages::ClassInfo *GUIItemExamine::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00720180 GUI::GUIItemExamine::GUIItemExamine

// FUNCTION: 0x007202B0
SmartData::SmartObject *GUIItemExamine::Clone()
{
    return new GUIItemExamine(*this);
}

// FUNCTION: 0x00720230 MessageRegistry::RegisterHandler<GUIItemExamine,ShowItemExamineMessage,{GUI::GUIItemExamine::HandleMessage,0}>

// FUNCTION: 0x00720320 GUI::GUIItemExamine::`scalar deleting destructor'

// FUNCTION: 0x00720340
void GUIItemExamine::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GUIItemExamine, ShowItemExamineMessage, &GUI::GUIItemExamine::HandleMessage>();
}

// FUNCTION: 0x00720350
void GUIItemExamine::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIItemExamine::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x007203A0 MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>

// FUNCTION: 0x00720460
GUIItemExamine::GUIItemExamine()
    : GUIScene(L"ItemExamine", L"ItemExamine", 4, 0, 0x20), itemToken(L""), rightSide(false), checkRequirements(false)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIItemExamine", this);
    AddNamedMember(L"ItemToken", &itemToken);
    AddNamedMember(L"RightSide", &rightSide);
    AddNamedMember(L"CheckRequirements", &checkRequirements);
    MessageFactoryRegistry::Get()->RegisterText<ShowItemExamineMessage>(L"ShowItemExamineMessage");
}
} // namespace GUI

// FUNCTION: 0x00AD76C0 `ShowItemExamineMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
