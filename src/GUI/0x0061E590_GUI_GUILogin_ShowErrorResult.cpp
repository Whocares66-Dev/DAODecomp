#pragma strict_gs_check(on)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace std {
template<> __declspec(noinline) basic_string<unsigned short>& basic_string<unsigned short>::operator=(const basic_string<unsigned short>&);
}
__forceinline void AssignErrorText(ECBase::ECString& dest, const std::wstring& source) {
 reinterpret_cast<std::basic_string<unsigned short>&>(dest) = reinterpret_cast<const std::basic_string<unsigned short>&>(source);
}
#define STDWSTRING_H
#define LOCSTRING_DTOR
#include <PopupData.h>
#pragma inline_depth(0)
__forceinline LocString::~LocString() {}
#pragma inline_depth(255)

class OnlineFeatures {
public:
 char pad0[0xed]; bool unkED;
 void SetPrcRebootFlag(unsigned char);
 ECBase::ECString GetErrorMessage(int code,int a,const wchar_t* b);
 void CancelLogin();
};
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
namespace GUI {
class GUIScene { public: int pad0[0xbc/4]; bool shown; };
class DragonAgeGUISystem {
public:
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~DragonAgeGUISystem();
 virtual bool Initialize(void*); virtual void vf18(); virtual void Shutdown(); virtual void Update(); virtual void CacheInGameScenes(); virtual void Unload(); virtual void SetGuiVisible(); virtual int SceneIdByName(void*); virtual void ShowScene(unsigned); virtual void CloseScene(int); virtual void HideScene(int); virtual void PopAllFullScreens(); virtual void OpenScreen(); virtual void CloseScreen(); virtual void HideScreen(); virtual void CacheScene(); virtual void UncacheScene(); virtual void InvokeOnScene(int,void*,void*); virtual void DisplayStatusMessage(void*,int); virtual GUIScene* Scene(int);
 bool ShowPopup(void*);
};
class GUILogin {
public: int pad0[0x308/4]; bool flag308, flag309;
 void HandleLoginState(int); void ShowErrorResult(int result,int a,const wchar_t* b);
};
}
class CClientExoApp { public: int pad0[0x158/4]; GUI::DragonAgeGUISystem* guiSystem; };
extern CClientExoApp* g_clientExoApp;
// FUNCTION: 0x0061E590
void GUI::GUILogin::ShowErrorResult(int result,int a,const wchar_t* b) {
 if (!g_clientExoApp) return;
 DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
 if (!gui) return;
 ECBase::ECString errText;
 if (!EclipseGame::Get()->GetOnlineFeatures()->unkED) gui->CloseScene(0x31);
 else EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
 PopupData popup;
 bool show = !gui->Scene(0x27)->shown;
 switch (result) {
 case -205: case -203: HandleLoginState(5); return;
 case -204: HandleLoginState(6); break;
 case 122:
  popup.first.AssignText(*LocString(0x5b68b).GetText());
  show=true;
  goto display;
 case 21:
  AssignErrorText(errText, EclipseGame::Get()->GetOnlineFeatures()->GetErrorMessage(21,a,b));
  popup.first.AssignText(errText);
  if (flag308) { EclipseGame::Get()->GetOnlineFeatures()->CancelLogin(); flag309=false; }
  goto display;
 default:
  AssignErrorText(errText, EclipseGame::Get()->GetOnlineFeatures()->GetErrorMessage(result,a,b));
  popup.first.AssignText(errText);
  show=true;
 display:
  *(unsigned char*)&popup.pad138=0;
  popup.locs28[0].SetStringId(0x4f76b);
  ((ECBase::ECString*)&popup.slots[0])->Assign(L"GUILogin.ErrorResult");
  if (show) gui->ShowPopup(&popup);
 }
}


