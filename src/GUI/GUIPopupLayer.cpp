#include "PCH/GUIPCH.h"
#include "GUI/GUIPopupLayer.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "Game/ScriptConstants.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/DataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PopupData.h"
#include "ScriptDialogResultMessage.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo ScriptDialogResultMessage::s_classInfo = {-1, 0};

Messages::ClassInfo GUI::GUIPopupLayer::s_classInfo = {-1, 0};

// FUNCTION: 0x00708C70
void GUI::GUIPopupLayer::ResetPopup()
{
    dialogBoxText.Set(L"");
    numButtons.Set(0);
    inputBox.Set(0);
    inputText.Set(L"");
    checkbox.Set(0);
    checkboxText.Set(L"");
    checkboxControlledAttribute.Set(L"");
    pickerList.Set(L"");
    pickerDescriptions.Set(L"");
    pickerDefault.Set(0);
    pickerResult.Set(0);
    label0.Set(L"");
    callback0.Set(L"");
    label1.Set(L"");
    callback1.Set(L"");
    label2.Set(L"");
    callback2.Set(L"");
    label3.Set(L"");
    callback3.Set(L"");
    itemSplitAmount.Set(0);
    itemSplitMax.Set(0);
    itemStack.Set(0xffffffff);
    filter.Set(0);
}

// FUNCTION: 0x00709080
Messages::Message *ScriptDialogResultMessage::Create()
{
    return new ScriptDialogResultMessage();
}

// FUNCTION: 0x00709100
Messages::ClassInfo *ScriptDialogResultMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00709130
Messages::Message *ScriptDialogResultMessage::Clone()
{
    return new ScriptDialogResultMessage(*this);
}

// FUNCTION: 0x007091B0
void ScriptDialogResultMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x007091D0
void ScriptDialogResultMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&dialogId);
    stream->ReadInt32(&resultCode);
    stream->ReadInt32(&targetObjectId);
}

// FUNCTION: 0x00709210
ECBase::ECString *ScriptDialogResultMessage::GetName()
{
    static ECBase::ECString s_name(L"ScriptDialogResultMessage");
    return &s_name;
}

// FUNCTION: 0x00709280
void GUI::GUIPopupLayer::SetPopupData(PopupData *popupData)
{
    ResetPopup();
    int count = 0;
    LocString *label = popupData->locs28;
    do
    {
        const ECBase::ECString *text = label->GetText();
        if (text->size() == 0)
            break;
        ++count;
        ++label;
    } while (count < 4);

    numButtons.Set(count);
    dialogBoxText.Set(*popupData->first.GetText());
    label0.Set(*popupData->locs28[0].GetText());
    label1.Set(*popupData->locs28[1].GetText());
    label2.Set(*popupData->locs28[2].GetText());
    label3.Set(*popupData->locs28[3].GetText());
    callback0.Set(popupData->slots[0]);
    callback1.Set(popupData->slots[1]);
    callback2.Set(popupData->slots[2]);
    callback3.Set(popupData->slots[3]);
    inputBox.Set(popupData->showInputBox);
    inputText.Set(*popupData->tail13c.GetText());
}

// FUNCTION: 0x00709400
GUI::GUIPopupLayer::~GUIPopupLayer()
{
}

// FUNCTION: 0x007095E0 [thunk]:GUI::GUIPopupLayer::`vector deleting destructor'

// FUNCTION: 0x007095F0 [thunk]:GUI::GUIPopupLayer::`vector deleting destructor'

// FUNCTION: 0x00709600 [thunk]:GUI::GUIPopupLayer::`vector deleting destructor'

// FUNCTION: 0x00709610
inline Messages::ClassInfo *GUI::GUIPopupLayer::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00709640 SmartData::Attribute<unsigned int,ObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00709670
GUI::GUIPopupLayer::GUIPopupLayer(const GUIPopupLayer &other)
    : GUIScene(other), dialogBoxText(other.dialogBoxText), numButtons(other.numButtons), inputBox(other.inputBox),
      inputText(other.inputText), filter(other.filter), checkbox(other.checkbox), checkboxText(other.checkboxText),
      checkboxControlledAttribute(other.checkboxControlledAttribute), pickerList(other.pickerList),
      pickerDescriptions(other.pickerDescriptions), pickerDefault(other.pickerDefault),
      pickerResult(other.pickerResult), label0(other.label0), callback0(other.callback0), label1(other.label1),
      callback1(other.callback1), label2(other.label2), callback2(other.callback2), label3(other.label3),
      callback3(other.callback3), itemSplitAmount(other.itemSplitAmount), itemSplitMax(other.itemSplitMax),
      itemStack(other.itemStack)
{
}

// FUNCTION: 0x007098C0
bool GUI::GUIPopupLayer::HandleMessage(const ScriptDialogResultMessage &message)
{
    bool result = false;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        ObjectId moduleId = module->CGameObject_data.Get();
        ObjectId creatureId = g_clientExoApp->GetControlledCreatureId();
        CScriptEvent *event = new CScriptEvent();
        event->creator = creatureId;
        event->SetObject(0, message.targetObjectId);
        event->type = ScriptConst::EVENT_TYPE_POPUP_RESULT;
        event->SetInteger(0, message.dialogId);
        event->SetInteger(1, message.resultCode);
        event->SetString(0, inputText.GetValueAddress());
        g_clientExoApp->aiMaster->DeliverNow(moduleId, moduleId, 10, event);

        IGUISystem *guiSystem = g_clientExoApp->guiSystem;
        if (guiSystem != 0)
        {
            DialogBoxClosedMessage closed;
            Messages::Send(&closed, guiSystem);
        }
        result = true;
    }
    return result;
}

// FUNCTION: 0x00709A00 MessageRegistry::RegisterHandler<GUI::GUIPopupLayer,ScriptDialogResultMessage,{GUI::GUIPopupLayer::HandleMessage,0}>

// FUNCTION: 0x00709A80
SmartData::SmartObject *GUI::GUIPopupLayer::Clone()
{
    return new GUIPopupLayer(*this);
}

// FUNCTION: 0x00709AF0 GUI::GUIPopupLayer::`scalar deleting destructor'

// FUNCTION: 0x00709B10
void GUI::GUIPopupLayer::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUIPopupLayer, ScriptDialogResultMessage, &GUI::GUIPopupLayer::HandleMessage>();
}

// FUNCTION: 0x00709B20
inline void GUI::GUIPopupLayer::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartObject::RegisterClass();
        }
        GUIPopupLayer::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00709B70 MessageFactoryRegistry::RegisterText<ScriptDialogResultMessage>

// FUNCTION: 0x00709C30
GUI::GUIPopupLayer::GUIPopupLayer()
    : GUIScene(L"PopupLayer", L"PopupLayer", 7, 0, 0x20), numButtons(0), inputBox(0), filter(0), checkbox(0),
      pickerDefault(0), pickerResult(0), itemSplitAmount(0), itemSplitMax(0), itemStack(0xffffffff)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIPopupLayer", this);
    AddNamedMember(L"DialogBoxText", &dialogBoxText);
    AddNamedMember(L"NumButtons", &numButtons);
    AddNamedMember(L"InputBox", &inputBox);
    AddNamedMember(L"InputText", &inputText);
    AddNamedMember(L"Filter", &filter);
    AddNamedMember(L"Checkbox", &checkbox);
    AddNamedMember(L"CheckboxText", &checkboxText);
    AddNamedMember(L"CheckboxControlledAttribute", &checkboxControlledAttribute);
    AddNamedMember(L"PickerList", &pickerList);
    AddNamedMember(L"PickerDescriptions", &pickerDescriptions);
    AddNamedMember(L"PickerDefault", &pickerDefault);
    AddNamedMember(L"PickerResult", &pickerResult);
    AddNamedMember(L"Label0", &label0);
    AddNamedMember(L"Callback0", &callback0);
    AddNamedMember(L"Label1", &label1);
    AddNamedMember(L"Callback1", &callback1);
    AddNamedMember(L"Label2", &label2);
    AddNamedMember(L"Callback2", &callback2);
    AddNamedMember(L"Label3", &label3);
    AddNamedMember(L"Callback3", &callback3);
    AddNamedMember(L"ItemSplitAmount", &itemSplitAmount);
    AddNamedMember(L"ItemSplitMax", &itemSplitMax);
    AddNamedMember(L"ItemStack", &itemStack);
    MessageFactoryRegistry::Get()->RegisterText<ScriptDialogResultMessage>(L"ScriptDialogResultMessage");
}

// FUNCTION: 0x00AD7470 `ScriptDialogResultMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
