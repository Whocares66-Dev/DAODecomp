#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "PopupData.h"
#include "ECBase/ECString.h"
#include "CreatureArea.h"
#include "Stub.h"

// From src/GUI/0x004B2C00_GUI_ShowDialogBoxOk.cpp
// Candidate for 0x004B2C00 GUI::ShowDialogBoxOk.

// ECString supplies the VC8 standard wide-string definition.

extern CClientExoApp *g_clientExoApp;

namespace GUI {
// FUNCTION: 0x004B2C00
void __stdcall ShowDialogBoxOk(unsigned int param_1) {
  PopupData popup;
  popup.first.SetStringId(param_1);
  *(volatile char *)&popup.pad138 = 0;
  popup.locs28[0].SetStringId(0x4f76b);
  ((ECBase::ECString &)popup.slots[0]).Assign(L"GUI.DialogBoxClosed");
  GUI::DragonAgeGUISystem *gui =
      (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
  if (gui != 0) {
    gui->ShowPopup(&popup);
  }
}
} // namespace GUI

// From src/GUI/0x005108E0_GUI_InstallScaleformAllocators.cpp
// Candidate for 0x005108E0 GUI::InstallScaleformAllocators. Check: python
// tools/daocheck.py <this file>

namespace GMemory {
void __stdcall SetAllocator(void *allocator);
void __stdcall SetDebugAllocator(void *allocator);
void __stdcall SetSystemAllocator(void *allocator);
} // namespace GMemory

namespace GUI {
extern int g_scaleformAllocator;
extern int g_scaleformDebugAllocator;

// FUNCTION: 0x005108E0
void __cdecl InstallScaleformAllocators() {
  GMemory::SetAllocator(&g_scaleformAllocator);
  GMemory::SetSystemAllocator(&g_scaleformAllocator);
  GMemory::SetDebugAllocator(&g_scaleformDebugAllocator);
}
} // namespace GUI

// From src/GUI/0x00523170_GUI_ReplaceExtension.cpp
namespace GUI {
// FUNCTION: 0x00523170
ECBase::ECString __stdcall ReplaceExtension(const ECBase::ECString &path,
                                            const ECBase::ECString &ext) {
  ECBase::ECString result(path);
  result = result.Left(result.length() - 4);
  result.append(ext);
  return result;
}
} // namespace GUI

// From src/GUI/0x00526430_GUI_RegisterMessageFactories.cpp
// Candidate for 0x00526430 GUI::RegisterMessageFactories.

namespace GUI {
class PrintToConsoleMessage;
class PrintToLogMessage;
class PrintToLogWindowMessage;
class RunConsoleCommandMessage;
class RunClientScriptMessage;
class RunScriptMessage;
class SetCursorMessage;
} // namespace GUI

class MessageFactoryRegistry {
public:
  static MessageFactoryRegistry *Get();
  template <class T> void RegisterText(const ECBase::ECString &name);
};

template <>
void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(
    const ECBase::ECString &name);
template <>
void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(
    const ECBase::ECString &name);
template <>
void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(
    const ECBase::ECString &name);
template <>
void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(
    const ECBase::ECString &name);
template <>
void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(
    const ECBase::ECString &name);
template <>
void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(
    const ECBase::ECString &name);
template <>
void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(
    const ECBase::ECString &name);

namespace GUI {

// FUNCTION: 0x00526430
void RegisterMessageFactories() {
  {
    MessageFactoryRegistry::Get()->RegisterText<PrintToConsoleMessage>(
        L"PrintToConsoleMessage");
  }
  {
    MessageFactoryRegistry::Get()->RegisterText<PrintToLogMessage>(
        L"PrintToLogMessage");
  }
  {
    MessageFactoryRegistry::Get()->RegisterText<PrintToLogWindowMessage>(
        L"PrintToLogWindowMessage");
  }
  {
    MessageFactoryRegistry::Get()->RegisterText<RunConsoleCommandMessage>(
        L"RunConsoleCommandMessage");
  }
  {
    MessageFactoryRegistry::Get()->RegisterText<RunClientScriptMessage>(
        L"RunClientScriptMessage");
  }
  {
    MessageFactoryRegistry::Get()->RegisterText<RunScriptMessage>(
        L"RunScriptMessage");
  }
  {
    MessageFactoryRegistry::Get()->RegisterText<SetCursorMessage>(
        L"SetCursorMessage");
  }
}

} // namespace GUI

// From src/GUI/0x0060CA10_GUI_WorldToMapPosition.cpp
extern CClientExoApp *g_clientExoApp;

namespace GUI {

// FUNCTION: 0x0060CA10
float *__stdcall WorldToMapPosition(float *out, float x, float y) {
  CreatureArea *area =
      (CreatureArea *)(g_clientExoApp->GetControlledCreatureArea());
  float a = reinterpret_cast<Stub *>((char *)area + 0x51c)->GetFloat_0xC();
  area = (CreatureArea *)(g_clientExoApp->GetControlledCreatureArea());
  float b = reinterpret_cast<Stub *>((char *)area + 0x52c)->GetFloat_0xC();
  area = (CreatureArea *)(g_clientExoApp->GetControlledCreatureArea());
  float c = reinterpret_cast<Stub *>((char *)area + 0x53c)->GetFloat_0xC();
  area = (CreatureArea *)(g_clientExoApp->GetControlledCreatureArea());
  float d = reinterpret_cast<Stub *>((char *)area + 0x50c)->GetFloat_0xC();
  area = (CreatureArea *)(g_clientExoApp->GetControlledCreatureArea());
  float e = area->f578;
  area = (CreatureArea *)(g_clientExoApp->GetControlledCreatureArea());
  float t = (x - a) / (c - a);
  float *o = out;
  o[0] = t * e;
  float t2 = (y - b) / (d - b);
  o[1] = t2 * area->f57c;
  o[2] = 0.0f;
  return o;
}

} // namespace GUI

// From src/GUI/0x007294F0_GUI_IntToStaticString.cpp
// FUNCTION: 0x007294F0
namespace GUI {
void *__stdcall IntToStaticString(int unused, int value) {
  static ECBase::ECString s_buffer;
  ((ECBase::ECString *)&s_buffer)->IntToWide(value);
  return &s_buffer;
}
} // namespace GUI
