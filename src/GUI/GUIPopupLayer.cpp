#include "PCH/GUIPCH.h"
#include "GUI/GUIPopupLayer.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PopupData.h"
#include "ScriptDialogResultMessage.h"

Messages::ClassInfo GUI::GUIPopupLayer::s_classInfo = {-1, 0};

template <class T, template <class> class Lookup>
static __forceinline void SetPopupAttribute(SmartData::Attribute<T, Lookup> &attribute,
                                            typename SmartData::AttributeArg<T>::Type value)
{
    attribute.Set(value);
}

// FUNCTION: 0x00708C70
void GUI::GUIPopupLayer::ResetPopup()
{
    SetPopupAttribute(a0c0, L"");
    SetPopupAttribute(a0e8, 0);
    SetPopupAttribute(a0f8, 0);
    SetPopupAttribute(a108, L"");
    SetPopupAttribute(a140, 0);
    SetPopupAttribute(a150, L"");
    SetPopupAttribute(a178, L"");
    SetPopupAttribute(a1a0, L"");
    SetPopupAttribute(a1c8, L"");
    SetPopupAttribute(a1f0, 0);
    SetPopupAttribute(a200, 0);
    SetPopupAttribute(a210, L"");
    SetPopupAttribute(a238, L"");
    SetPopupAttribute(a260, L"");
    SetPopupAttribute(a288, L"");
    SetPopupAttribute(a2b0, L"");
    SetPopupAttribute(a2d8, L"");
    SetPopupAttribute(a300, L"");
    SetPopupAttribute(a328, L"");
    SetPopupAttribute(a350, 0);
    SetPopupAttribute(a360, 0);
    SetPopupAttribute(a370, static_cast<unsigned int>(-1));
    SetPopupAttribute(a130, 0);
}
