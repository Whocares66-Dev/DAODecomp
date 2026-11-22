namespace std {
struct wstring { int data[7]; wstring(const wchar_t*); ~wstring(); };
template<class T> struct _Tree {
 struct Node { Node *left, *parent, *right; char pad[9]; char nil; };
 char pad[4]; Node* head; int size; int unk;
 Node* _Buynode();
 __forceinline _Tree() { head=_Buynode(); head->nil=1; head->parent=head; head->left=head; head->right=head; size=0; }
 ~_Tree();
};
}
namespace Core { template<class K,class V> struct Map { std::_Tree<int> map; V defaultValue; __forceinline Map():defaultValue(0) {} ~Map(); }; }
namespace GuiExternal { void AbilityExists(); }
namespace GuiExternal { void AddTokenObserver(); }
namespace GuiExternal { void AddTokenObserverWithID(); }
namespace GuiExternal { void FilterKeyboardInput(); }
namespace GuiExternal { void GetCurrentModuleName(); }
namespace GuiExternal { void GetMainModuleName(); }
namespace GuiExternal { void GetNumber(); }
namespace GuiExternal { void GetString(); }
namespace GuiExternal { void GetValue(); }
namespace GuiExternal { void ReplaceDesignerTags(); }
namespace GuiExternal { void SendMessage(); }
namespace GuiExternal { void SendTelemetryInfo(); }
namespace GuiFSCommand { void ActivateContext(); }
namespace GuiFSCommand { void AddTokenObserver(); }
namespace GuiFSCommand { void AdvanceFrame(); }
namespace GuiFSCommand { void BlockGameMessage(); }
namespace GuiFSCommand { void BlockGameMessagesByDefault(); }
namespace GuiFSCommand { void BlockGameState(); }
namespace GuiFSCommand { void BlockGameStatesByDefault(); }
namespace GuiFSCommand { void CreateContext(); }
namespace GuiFSCommand { void DeactivateContext(); }
namespace GuiFSCommand { void EnableGameMessage(); }
namespace GuiFSCommand { void EnableGameState(); }
namespace GuiFSCommand { void FormatFloat(); }
namespace GuiFSCommand { void Get2DAHash(); }
namespace GuiFSCommand { void Get2DAValue(); }
namespace GuiFSCommand { void Get2DAValueByColumnName(); }
namespace GuiFSCommand { void Get2DAValueByIndex(); }
namespace GuiFSCommand { void Get2DAValueByRowIndexColumnHash(); }
namespace GuiFSCommand { void Get2DAValueByRowIndexColumnName(); }
namespace GuiFSCommand { void GetGameStateValue_Float(); }
namespace GuiFSCommand { void GetM2DAValue(); }
namespace GuiFSCommand { void GetM2DAValueByIndex(); }
namespace GuiFSCommand { void GetNum2DARows(); }
namespace GuiFSCommand { void GetNumMembers(); }
namespace GuiFSCommand { void GetTlkString(); }
namespace GuiFSCommand { void GetValue(); }
namespace GuiFSCommand { void HideGuiScene(); }
namespace GuiFSCommand { void ListMemberNames(); }
namespace GuiFSCommand { void LoadModule(); }
namespace GuiFSCommand { void LoadMovie(); }
namespace GuiFSCommand { void PlayGUISound(); }
namespace GuiFSCommand { void PlayMovie(); }
namespace GuiFSCommand { void PlaySound(); }
namespace GuiFSCommand { void PopContext(); }
namespace GuiFSCommand { void PostMessage(); }
namespace GuiFSCommand { void PushContext(); }
namespace GuiFSCommand { void QuitGame(); }
namespace GuiFSCommand { void RemoveTokenObserver(); }
namespace GuiFSCommand { void RemoveTokenObserverByID(); }
namespace GuiFSCommand { void ReplaceDesignerTags(); }
namespace GuiFSCommand { void SendMessage(); }
namespace GuiFSCommand { void SetCursor(); }
namespace GuiFSCommand { void SetTimeScale(); }
namespace GuiFSCommand { void SetValue(); }
namespace GuiFSCommand { void SetValueUnicode(); }
namespace GuiFSCommand { void StopGUISound(); }
namespace GuiFSCommand { void StopMovie(); }
namespace GuiFSCommand { void Warning(); }
namespace Stub { void NoOp(); }
class GuiCommands { public:
 Core::Map<unsigned int,void*> fsCommands, externalInterfaceCommands;
 GuiCommands();
 void RegisterFSCommand(const std::wstring&, void(*)());
 void RegisterExternalInterface(const std::wstring&, void(*)());
};
// FUNCTION: 0x00521AF0
GuiCommands::GuiCommands() {
 { std::wstring name(L"Warning"); RegisterFSCommand(name, GuiFSCommand::Warning); }
 { std::wstring name(L"AddTokenObserver"); RegisterFSCommand(name, GuiFSCommand::AddTokenObserver); }
 { std::wstring name(L"RemoveTokenObserver"); RegisterFSCommand(name, GuiFSCommand::RemoveTokenObserver); }
 { std::wstring name(L"RemoveTokenObserverByID"); RegisterFSCommand(name, GuiFSCommand::RemoveTokenObserverByID); }
 { std::wstring name(L"SendMessage"); RegisterFSCommand(name, GuiFSCommand::SendMessage); }
 { std::wstring name(L"PostMessage"); RegisterFSCommand(name, GuiFSCommand::PostMessage); }
 { std::wstring name(L"LoadMovie"); RegisterFSCommand(name, GuiFSCommand::LoadMovie); }
 { std::wstring name(L"PlayMovie"); RegisterFSCommand(name, GuiFSCommand::PlayMovie); }
 { std::wstring name(L"StopMovie"); RegisterFSCommand(name, GuiFSCommand::StopMovie); }
 { std::wstring name(L"HideGuiScene"); RegisterFSCommand(name, GuiFSCommand::HideGuiScene); }
 { std::wstring name(L"LoadModule"); RegisterFSCommand(name, GuiFSCommand::LoadModule); }
 { std::wstring name(L"QuitGame"); RegisterFSCommand(name, GuiFSCommand::QuitGame); }
 { std::wstring name(L"PlaySound"); RegisterFSCommand(name, GuiFSCommand::PlaySound); }
 { std::wstring name(L"GetValue"); RegisterFSCommand(name, GuiFSCommand::GetValue); }
 { std::wstring name(L"SetValue"); RegisterFSCommand(name, GuiFSCommand::SetValue); }
 { std::wstring name(L"SetValueUnicode"); RegisterFSCommand(name, GuiFSCommand::SetValueUnicode); }
 { std::wstring name(L"GetNumMembers"); RegisterFSCommand(name, GuiFSCommand::GetNumMembers); }
 { std::wstring name(L"ListMemberNames"); RegisterFSCommand(name, GuiFSCommand::ListMemberNames); }
 { std::wstring name(L"SetTimeScale"); RegisterFSCommand(name, GuiFSCommand::SetTimeScale); }
 { std::wstring name(L"ReplaceDesignerTags"); RegisterFSCommand(name, GuiFSCommand::ReplaceDesignerTags); }
 { std::wstring name(L"Get2DAHash"); RegisterFSCommand(name, GuiFSCommand::Get2DAHash); }
 { std::wstring name(L"GetNum2DARows"); RegisterFSCommand(name, GuiFSCommand::GetNum2DARows); }
 { std::wstring name(L"Get2DAValue"); RegisterFSCommand(name, GuiFSCommand::Get2DAValue); }
 { std::wstring name(L"Get2DAValueByColumnName"); RegisterFSCommand(name, GuiFSCommand::Get2DAValueByColumnName); }
 { std::wstring name(L"Get2DAValueByIndex"); RegisterFSCommand(name, GuiFSCommand::Get2DAValueByIndex); }
 { std::wstring name(L"Get2DAValueByRowIndexColumnHash"); RegisterFSCommand(name, GuiFSCommand::Get2DAValueByRowIndexColumnHash); }
 { std::wstring name(L"Get2DAValueByRowIndexColumnName"); RegisterFSCommand(name, GuiFSCommand::Get2DAValueByRowIndexColumnName); }
 { std::wstring name(L"GetNumM2DARows"); RegisterFSCommand(name, GuiFSCommand::GetNum2DARows); }
 { std::wstring name(L"GetM2DAValue"); RegisterFSCommand(name, GuiFSCommand::GetM2DAValue); }
 { std::wstring name(L"GetM2DAValueByIndex"); RegisterFSCommand(name, GuiFSCommand::GetM2DAValueByIndex); }
 { std::wstring name(L"GetTlkString"); RegisterFSCommand(name, GuiFSCommand::GetTlkString); }
 { std::wstring name(L"PlayGUISound"); RegisterFSCommand(name, GuiFSCommand::PlayGUISound); }
 { std::wstring name(L"StopGUISound"); RegisterFSCommand(name, GuiFSCommand::StopGUISound); }
 { std::wstring name(L"AdvanceFrame"); RegisterFSCommand(name, GuiFSCommand::AdvanceFrame); }
 { std::wstring name(L"CreateContext"); RegisterFSCommand(name, GuiFSCommand::CreateContext); }
 { std::wstring name(L"PushContext"); RegisterFSCommand(name, GuiFSCommand::PushContext); }
 { std::wstring name(L"PopContext"); RegisterFSCommand(name, GuiFSCommand::PopContext); }
 { std::wstring name(L"ActivateContext"); RegisterFSCommand(name, GuiFSCommand::ActivateContext); }
 { std::wstring name(L"DeactivateContext"); RegisterFSCommand(name, GuiFSCommand::DeactivateContext); }
 { std::wstring name(L"EnableGameState"); RegisterFSCommand(name, GuiFSCommand::EnableGameState); }
 { std::wstring name(L"BlockGameState"); RegisterFSCommand(name, GuiFSCommand::BlockGameState); }
 { std::wstring name(L"BlockGameStatesByDefault"); RegisterFSCommand(name, GuiFSCommand::BlockGameStatesByDefault); }
 { std::wstring name(L"EnableGameMessage"); RegisterFSCommand(name, GuiFSCommand::EnableGameMessage); }
 { std::wstring name(L"BlockGameMessage"); RegisterFSCommand(name, GuiFSCommand::BlockGameMessage); }
 { std::wstring name(L"BlockGameMessagesByDefault"); RegisterFSCommand(name, GuiFSCommand::BlockGameMessagesByDefault); }
 { std::wstring name(L"GetGameStateValue_Bool"); RegisterFSCommand(name, Stub::NoOp); }
 { std::wstring name(L"GetGameStateValue_Int"); RegisterFSCommand(name, Stub::NoOp); }
 { std::wstring name(L"GetGameStateValue_Float"); RegisterFSCommand(name, GuiFSCommand::GetGameStateValue_Float); }
 { std::wstring name(L"GetGameStateValue_Point"); RegisterFSCommand(name, Stub::NoOp); }
 { std::wstring name(L"FormatFloat"); RegisterFSCommand(name, GuiFSCommand::FormatFloat); }
 { std::wstring name(L"SetCursor"); RegisterFSCommand(name, GuiFSCommand::SetCursor); }
 { std::wstring name(L"AddTokenObserver"); RegisterExternalInterface(name, GuiExternal::AddTokenObserver); }
 { std::wstring name(L"AddTokenObserverWithID"); RegisterExternalInterface(name, GuiExternal::AddTokenObserverWithID); }
 { std::wstring name(L"GetValue"); RegisterExternalInterface(name, GuiExternal::GetValue); }
 { std::wstring name(L"GetNumber"); RegisterExternalInterface(name, GuiExternal::GetNumber); }
 { std::wstring name(L"GetString"); RegisterExternalInterface(name, GuiExternal::GetString); }
 { std::wstring name(L"ReplaceDesignerTags"); RegisterExternalInterface(name, GuiExternal::ReplaceDesignerTags); }
 { std::wstring name(L"SendTelemetryInfo"); RegisterExternalInterface(name, GuiExternal::SendTelemetryInfo); }
 { std::wstring name(L"SendMessage"); RegisterExternalInterface(name, GuiExternal::SendMessage); }
 { std::wstring name(L"FilterKeyboardInput"); RegisterExternalInterface(name, GuiExternal::FilterKeyboardInput); }
 { std::wstring name(L"GetCurrentModuleName"); RegisterExternalInterface(name, GuiExternal::GetCurrentModuleName); }
 { std::wstring name(L"GetMainModuleName"); RegisterExternalInterface(name, GuiExternal::GetMainModuleName); }
 { std::wstring name(L"AbilityExists"); RegisterExternalInterface(name, GuiExternal::AbilityExists); }
}

