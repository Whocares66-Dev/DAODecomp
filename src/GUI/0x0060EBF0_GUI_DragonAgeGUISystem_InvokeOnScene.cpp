void __cdecl operator delete(void*) throw();
namespace std {
class wstring { public: int hdr; wchar_t buf[8]; unsigned size, res; wstring() {} ~wstring(); };
class string { public: int hdr; char buf[16]; unsigned size, res;
 void _Tidy() { if (res >= 16) ::operator delete(*(void**)buf); res=15; size=0; buf[0]=0; }
 __forceinline ~string() throw() { _Tidy(); }
 const char* c_str() const { return res >= 16 ? *(const char* const*)buf : buf; }
};
}
extern int DAT_00ADEE0C;
namespace ECBase { class ECString { public: std::wstring Trim(const wchar_t*); std::string FUN_004C3AE0(); }; }
class Stub { public: void* GetAddress_0xC(); };
class GuiMovie { public: void Invoke(const char*, void*, void*, int); };
namespace GUI {
class GUIScene { public: char pad0[0x74]; Stub unk74; };
class ScaleformManager { public: GuiMovie* FindMovie(void*); };
class DragonAgeGUISystem { public:
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~DragonAgeGUISystem();
 virtual bool Initialize(void*); virtual void vf18(); virtual void Shutdown(); virtual void Update(); virtual void CacheInGameScenes(); virtual void Unload(); virtual void SetGuiVisible(); virtual void SceneIdByName(); virtual void ShowScene(unsigned); virtual bool CloseScene(int); virtual bool HideScene(int); virtual void PopAllFullScreens(); virtual void OpenScreen(); virtual void CloseScreen(); virtual void HideScreen(); virtual void CacheScene(); virtual void UncacheScene();
 virtual void InvokeOnScene(int, ECBase::ECString*, ECBase::ECString*); virtual void DisplayStatusMessage(void*, int); virtual GUIScene* Scene(int);
 int pad0[0x47]; ScaleformManager* scaleformManager;
};
}
// FUNCTION: 0x0060EBF0
void GUI::DragonAgeGUISystem::InvokeOnScene(int sceneId, ECBase::ECString* function, ECBase::ECString* argument)
{
 GUIScene* scene = Scene(sceneId);
 if (scene != 0) {
  GuiMovie* movie = scaleformManager->FindMovie(scene->unk74.GetAddress_0xC());
  if (movie != 0) {
   std::wstring a = argument->Trim((const wchar_t*)&DAT_00ADEE0C);
   struct V { int type; int p1; const wchar_t* str; int p3;
    __forceinline void Set(const wchar_t* s) { type = 5; str = s; } __forceinline V() : type(0) {} __forceinline V(const wchar_t* s) : type(5), str(s) {} };
   V result;
   V args[1];
   args[0].Set((a.res >= 8) ? *(wchar_t**)a.buf : a.buf);
   movie->Invoke(function->FUN_004C3AE0().c_str(), &result, &args, 1);
  }
 }
}



