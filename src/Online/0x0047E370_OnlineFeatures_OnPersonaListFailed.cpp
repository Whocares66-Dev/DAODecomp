#include <stdlib.h>
// Local declarations for engine conversions absent from the shared header.
#define Left(...) Left(__VA_ARGS__); static ECString __thiscall FromLong(long, const wchar_t*); std::string FUN_004C3AE0(); ECString& append(const ECString&)
#include "ECBase/ECString.h"
#undef Left
namespace GUI { class GUILogin { public: void ShowErrorResult(int,int,int); }; }
class FeslBuffer { public: FeslBuffer(const char*, char, int, int); ~FeslBuffer(); char pad[0x4c]; };
class FeslServices { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54(FeslBuffer*); virtual void vf58(); virtual void vf5C(); virtual GUI::GUILogin* vf60(int);
};
class CClientExoApp { public: char pad0[0x158]; FeslServices* guiSystem; };
extern CClientExoApp* g_clientExoApp;
FeslServices* FUN_0041E260();
class OnlineFeatures { public: ECBase::ECString GetFeslErrorText(int,int,void*); virtual void OnPersonaListFailed(int); };
// FUNCTION: 0x0047E370
void OnlineFeatures::OnPersonaListFailed(int errorCode) {
 ECBase::ECString errorText = GetFeslErrorText(errorCode,0,0);
 if (errorCode == 0x15) {
  ECBase::ECString dragon(L"DragonAge_");
  dragon.append(ECBase::ECString::FromLong(rand(),0));
  if (dragon.size() > 0x3f) dragon = dragon.Left(0x3f);
  FeslBuffer text(dragon.FUN_004C3AE0().c_str(),1,0,0);
  FUN_0041E260()->vf54(&text);
 } else if (g_clientExoApp != 0) {
  FeslServices* system = g_clientExoApp->guiSystem;
  if (system) {
  GUI::GUILogin* login = system->vf60(0x27);
  if (login) login->ShowErrorResult(errorCode,0,0);
  }
 }
}


