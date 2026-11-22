namespace std { class wstring { public: int data[7]; wstring(const wchar_t*); ~wstring(); }; }
class CClientExoApp { public: void SendShutdownTelemetry(); }; extern CClientExoApp* g_clientExoApp;
class AddInsManager { public: void ReleaseAllResources(); };
class OnlineFeatures { public: void Shutdown(); };
namespace ECResMan { class ResMan { public: bool ReleaseRim(void*); }; ResMan* Manager(); }
namespace Graphics { void SetMultiProcessorMode(bool); }
namespace EngineServices { int Get(); void* GetLog(); }
class ECLog { public: static void Log(void*, const wchar_t*, int, unsigned short, const wchar_t*, ...); };
class Stub { public: bool ReturnTrue(); static bool ReturnFalse(); };
class CClientOptions { public: static void DestroyGlobals(); };
void FUN_0042EBD0();
class EclipseGame { public:
 char pad0[0x1ec]; unsigned char unk1EC; char pad1[0x25b-0x1ed]; unsigned char field25b;
 bool ShutdownSystems(); bool ShutdownStart(); bool ShutdownGame(); bool ShutdownWorldDatabase(); bool ShutdownGUI(); bool ShutdownGraphics(); bool ShutdownSound(); bool ShutdownFacialAnimation(); bool ShutdownPhysics(); bool ShutdownResourceManager(); bool ShutdownUtilities(); AddInsManager* GetAddInManager(); OnlineFeatures* GetOnlineFeatures();
};
#define LOG(line,level,msg) if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", line, level, L##msg)
// FUNCTION: 0x004044F0
bool EclipseGame::ShutdownSystems() {
 g_clientExoApp->SendShutdownTelemetry();
 LOG(0x766,0x16,"Shutdown - Start");
 field25b=1; Graphics::SetMultiProcessorMode(false);
 if (unk1EC == 1) return false;
 unsigned char failed=0;
 if (!ShutdownStart()) failed=true;
 LOG(0x781,0x16,"Shutdown - Game");
 if (!ShutdownGame()) failed=true;
 LOG(0x78a,0x16,"Shutdown - World Database");
 if (!ShutdownWorldDatabase()) { LOG(0x78e,0,"Shutdown of world database system failed"); failed=true; }
 LOG(0x793,0x16,"Shutdown - GUI");
 if (!ShutdownGUI()) { LOG(0x797,0,"Shutdown of GUI system failed"); failed=true; }
 LOG(0x79c,0x16,"Shutdown - Console");
 if (!((Stub*)this)->ReturnTrue()) { LOG(0x7a0,0,"Shutdown of graphics system failed"); failed=true; }
 LOG(0x7a5,0x16,"Shutdown - Input");
 if (!((Stub*)this)->ReturnTrue()) { LOG(0x7a9,0,"Shutdown of input system failed"); failed=true; }
 { std::wstring name(L"globalvfx.rim"); ECResMan::Manager()->ReleaseRim(&name); }
 { std::wstring name(L"guiglobal.rim"); ECResMan::Manager()->ReleaseRim(&name); }
 { std::wstring name(L"designerscripts.rim"); ECResMan::Manager()->ReleaseRim(&name); }
 { std::wstring name(L"global.rim"); ECResMan::Manager()->ReleaseRim(&name); }
 LOG(0x7b6,0x16,"Shutdown - Graphics");
 if (!ShutdownGraphics()) { LOG(0x7ba,0,"Shutdown of graphics system failed"); failed=true; }
 LOG(0x7bf,0x16,"Shutdown - Sound");
 if (!ShutdownSound()) { LOG(0x7c3,0,"Shutdown of sound system failed"); failed=true; }
 if (!ShutdownFacialAnimation()) failed=true;
 LOG(0x7d0,0x16,"Shutdown - Physics");
 if (!ShutdownPhysics()) { LOG(0x7d4,0,"Shutdown of Physics systems failed"); failed=true; }
 GetAddInManager()->ReleaseAllResources(); FUN_0042EBD0();
 LOG(0x7e1,0x16,"Shutdown - Online Features");
 GetOnlineFeatures()->Shutdown();
 LOG(0x7e6,0x16,"Shutdown - Resource Manager");
 if (!ShutdownResourceManager()) { LOG(0x7ea,0,"Shutdown of resource manager failed"); failed=true; }
 CClientOptions::DestroyGlobals();
 LOG(0x7f2,0x16,"Shutdown - Utilities"); ShutdownUtilities();
 LOG(0x802,0x16,"Shutdown - Shutdown complete");
 return failed != 1;
}


