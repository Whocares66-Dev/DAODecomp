#include "FloatyLayer.h"
#include "CClientExoApp.h"
#include "Graphics/ICamera.h"
#include "Stub.h"
#include "Floaty.h"
#include "StatsFloaty.h"
#include "ActionBarFloaty.h"
#include <string.h>
#include "World.h"

#include <vector>

#include "OffscreenIndicatorFloaty.h"
#undef unk10
#undef countdown1C

// These batch operations are out of line in the executable.
template <>
__declspec(noinline) void
std::vector<unsigned int>::push_back(const unsigned int &);
template <>
__declspec(noinline) void std::vector<void *>::push_back(void *const &);
template <>
__declspec(noinline) void std::vector<int *>::push_back(int *const &);

extern std::vector<void *> g_floatyBatchCreateIDs;

extern std::vector<int *> g_floatyBatchCreateSymbolIDs;

extern std::vector<void *> g_floatyBatchDestroyIDs;

extern std::vector<void *> g_floatyBatchShowIDs;

extern std::vector<void *> g_floatyBatchHideIDs;

extern void *g_graphics;

extern CClientExoApp *g_clientExoApp;

class CameraControllerExplore {
public:
  virtual void vf00();
  virtual void vf04();
  virtual void vf08();
  virtual void vf0C();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1C();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2C();
  virtual void vf30();
  virtual void vf34();
  virtual void vf38();
  virtual bool IsTacticalCamera();
};

class GameModeController {
public:
  char pad0[0x60];
  CameraControllerExplore *cameraController;
};

extern std::vector<void *> g_floatyBatchUpdateOffscreenIDs;

extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenTypes;

extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenXs;

extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenYs;

class GFxValue {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Null = 1,
    VT_Boolean = 2,
    VT_Number = 3
  };
  GFxValue();
  void SetNumber(double v) {
    Type = VT_Number;
    Value.NValue = v;
  }
  void SetBoolean(bool v) {
    Type = VT_Boolean;
    Value.BValue = v;
  }
  ValueType Type;
  union ValueUnion {
    double NValue;
    bool BValue;
  } Value;
};

class GuiMovie {
public:
  void Invoke(const char *method, GFxValue *result, GFxValue *args, int count);
};

namespace GUI {
class ScaleformManager {
public:
  GuiMovie *FindMovie(const std::wstring &name);
};
} // namespace GUI

#define V10(n)                                                                 \
  virtual void vf##n##0();                                                     \
  virtual void vf##n##1();                                                     \
  virtual void vf##n##2();                                                     \
  virtual void vf##n##3();                                                     \
  virtual void vf##n##4();                                                     \
  virtual void vf##n##5();                                                     \
  virtual void vf##n##6();                                                     \
  virtual void vf##n##7();                                                     \
  virtual void vf##n##8();                                                     \
  virtual void vf##n##9();

extern GUI::ScaleformManager *g_scaleformManager;

extern std::wstring g_floatyLayerMovieName;

// From src/GUI/0x00764550_Floaty_Floaty.cpp
// FUNCTION: 0x00764550
Floaty::Floaty() : unk28(0) {}

// From src/GUI/0x00764570_Floaty_Floaty.cpp
// FUNCTION: 0x00764570
Floaty::~Floaty() throw() {}

// From src/GUI/0x00764580_Floaty_Init.cpp
// FUNCTION: 0x00764580
void Floaty::Init(bool announce, void *obj, unsigned int id) {
  unk1C = -1.0f;
  unk10 = obj;
  unk14 = id;
  unk18 = false;
  unk20 = false;
  unk21 = false;
  unk22 = false;
  unk24 = 0;
  ClearUnk40();
}

// From src/GUI/0x007645C0_StatsFloaty_StatsFloaty.cpp
// FUNCTION: 0x007645C0
StatsFloaty::StatsFloaty() {}

// From src/GUI/0x007645D0_StatsFloaty_IsKind.cpp
// FUNCTION: 0x007645D0
bool StatsFloaty::IsKind(int kind) { return kind == 1; }

// From src/GUI/0x00764630_ActionBarFloaty_ActionBarFloaty.cpp
// FUNCTION: 0x00764630
ActionBarFloaty::ActionBarFloaty() : Floaty() {}

// From src/GUI/0x00764640_ActionBarFloaty_IsKind.cpp
// FUNCTION: 0x00764640
bool ActionBarFloaty::IsKind(int kind) { return kind == 4; }

// From src/GUI/0x00764650_OffscreenIndicatorFloaty_OffscreenIndicatorFloaty.cpp
// FUNCTION: 0x00764650
OffscreenIndicatorFloaty::OffscreenIndicatorFloaty() : Floaty() {}

// From src/GUI/0x00764660_OffscreenIndicatorFloaty_IsKind.cpp
// FUNCTION: 0x00764660
bool OffscreenIndicatorFloaty::IsKind(int kind) { return kind == 5; }

// From src/GUI/0x00764760_OffscreenIndicatorFloaty_OnSignalDamage.cpp
// FUNCTION: 0x00764760
void OffscreenIndicatorFloaty::OnSignalDamage(void *creature) {
  static float s_damageHighlightSeconds = 2.0f;
  Stub *s = reinterpret_cast<Stub *>((char *)creature + 0x4e8);
  char cVar1 = s->GetByte_0xC();
  if (cVar1 != 0) {
    this->unk1C = s_damageHighlightSeconds;
  }
}

// From src/GUI/0x007647B0_Floaty_QueueCreate.cpp
// FUNCTION: 0x007647B0
void Floaty::QueueCreate(int symbolId) {
  g_floatyBatchCreateIDs.push_back(reinterpret_cast<void *const &>(unk14));
  g_floatyBatchCreateSymbolIDs.push_back(
      reinterpret_cast<int *const &>(symbolId));
}

// From src/GUI/0x007647D0_Floaty_QueueDestroy.cpp
// FUNCTION: 0x007647D0
void Floaty::QueueDestroy() {
  g_floatyBatchDestroyIDs.push_back(reinterpret_cast<void *const &>(unk14));
}

// From src/GUI/0x007647E0_Floaty_Show.cpp
// FUNCTION: 0x007647E0
void Floaty::Show() {
  unk18 = true;
  g_floatyBatchShowIDs.push_back(reinterpret_cast<void *const &>(unk14));
}

// From src/GUI/0x00764800_Floaty_Hide.cpp
// FUNCTION: 0x00764800
void Floaty::Hide() {
  unk18 = false;
  g_floatyBatchHideIDs.push_back(reinterpret_cast<void *const &>(unk14));
}

// From src/GUI/0x00764820_Floaty_Update.cpp
// FUNCTION: 0x00764820
void Floaty::Update(float dt) {
  unk21 = false;
  if (unk1C > 0.0f) {
    float t = unk1C - dt;
    unk1C = t;
    if (t < 0.0f) {
      unk20 = true;
      return;
    }
  }
  Math::Vector4f pos;
  pos.x = 0.0f;
  pos.y = 0.0f;
  pos.z = 0.0f;
  if (unk22) {
    *(__m128 *)&pos = *(__m128 *)&unk30;
  } else {
    void *obj = unk10;
    *(__m128 *)&pos = *(__m128 *)((char *)obj + 0x120);
    typedef float(__thiscall * VF)(void *, int);
    pos.z = (float)(((VF *)(*(int *)obj + 0x1b0))[0](obj, 0) +
                    0.10000000149011612 + pos.z);
  }
  Vector3 local40;
  local40.x = 0.0f;
  local40.y = 0.0f;
  typedef void *(__thiscall * GF)(void *);
  bool onScreen = false;
  void *obj2 = ((GF)(*(void ***)g_graphics)[0x24 / 4])(g_graphics);
  bool bVar3 = false;
  Stub *stub = (Stub *)obj2;
  Graphics::ICamera *piVar4 = ((Graphics::ICamera *)(stub->GetDword_0xC0()));
  if (piVar4 != 0) {
    FloatyLayer::Get()->WorldToStage((const float *)&pos, &local40.x,
                                     &local40.y, &onScreen);
    if (onScreen) {
      if (IsKind(1) || IsKind(2)) {
        bVar3 = true;
      } else {
        int iVar5 = *(int *)((char *)unk10 + 0x41c);
        if (iVar5 == 0 || *(int *)(iVar5 + 0x100) == 1) {
          Math::Vector4f tmp;
          tmp.x = 0.0f;
          tmp.y = 0.0f;
          tmp.z = 0.0f;
          piVar4->GetPosition((float *)(&tmp));
          World *world = (World *)(g_clientExoApp->field10C);
          if (world != 0 && world->IsRayClear(&tmp, &pos, 0x3024, 0.0f)) {
            bVar3 = true;
          }
        }
      }
    }
  }
  int gm = g_clientExoApp->GetGameMode();
  bool bVar2 = gm == 0 || gm == 1 || gm == 0xc;
  if (onScreen) {
    if (bVar3) {
      if (!bVar2)
        goto hide;
      if (!unk18) {
        Show();
        goto visible;
      }
    }
    if (bVar2 && bVar3)
      goto visible;
  }
hide:
  if (!unk18)
    return;
  Hide();
visible:
  if (unk18) {
    Math::Vector4f tmp;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    piVar4->GetPosition((float *)(&tmp));
    local40.z = Math::Vector4f::Distance(pos, tmp);
    if (local40.NotEquals3(&unk40)) {
      unk40 = local40;
      unk21 = true;
    }
  }
}

// From src/GUI/0x00764A40_StatsFloaty_Init.cpp
// FUNCTION: 0x00764A40
void StatsFloaty::Init(bool announce, void *obj, unsigned int id) {
  Floaty::Init(announce, obj, id);
  memset(&unk50, 0, 16);
  if (announce) {
    QueueCreate(0);
  }
}

// From src/GUI/0x00764AE0_ActionBarFloaty_Init.cpp
// FUNCTION: 0x00764AE0
void ActionBarFloaty::Init(bool announce, void *obj, unsigned int id) {
  Floaty::Init(announce, obj, id);
  unk50 = -1.0f;
  unk54 = false;
  if (announce) {
    QueueCreate(3);
  }
}

// From src/GUI/0x00764B20_ActionBarFloaty_Update.cpp
// FUNCTION: 0x00764B20
void ActionBarFloaty::Update(float dt) {
  Floaty::Update(dt);
  FloatyTarget *p = static_cast<FloatySource *>(unk10)->GetTarget();
  if (p == 0)
    return;
  GuiMovie *m = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
  if (m == 0)
    return;
  float f = ((FloatyData *)p->GetFloatyData2())->value.GetFloat_0xC();
  bool c = p->GetFloatyData()->flag;
  if (f != unk50 || c != unk54) {
    GFxValue args[3];
    args[0].SetNumber(unk14);
    args[1].SetNumber(f);
    args[2].SetBoolean(p->GetFloatyData()->flag);
    m->Invoke("FloatyLayer.UpdateActionBarFloatyData", 0, args, 3);
  }
  unk54 = c;
  unk50 = f;
}

// From src/GUI/0x00764C30_OffscreenIndicatorFloaty_Init.cpp
// FUNCTION: 0x00764C30
void OffscreenIndicatorFloaty::Init(bool announce, void *obj, unsigned int id) {
  Floaty::Init(announce, obj, id);
  unk50 = 0;
  unk54 = 0;
  if (announce) {
    Floaty::QueueCreate(4);
  }
}

// From src/GUI/0x00765210_OffscreenIndicatorFloaty_Update.cpp
// FUNCTION: 0x00765210
void OffscreenIndicatorFloaty::Update(float dt) {
  float zero = 0.0f;
  if (unk1C > zero) {
    dt = unk1C - dt;
    unk1C = dt;
    if (dt < 0.0f) {
      unk20 = 1;
      return;
    }
  }
  CCObject *obj = reinterpret_cast<FloatyTarget *&>(Floaty::unk10)->vf04();
  if (obj == 0) {
    return;
  }
  *(int *)&dt = 0;
  int a0 = 0;
  obj->GetOffscreenIndicatorPosition((int *)&dt, &a0);
  int gameMode = g_clientExoApp->GetGameMode();
  char cVar1 = reinterpret_cast<Stub *>(reinterpret_cast<char *>(obj) + 0x4F8)
                   ->GetByte_0xC();
  int a1;
  bool show;
  if (cVar1 != 0) {
    a1 = 0;
    show = gameMode == 1 && g_clientExoApp->gameModeController->cameraController
                                ->IsTacticalCamera();
  } else {
    show = gameMode == 1;
    a1 = 1;
  }
  if (show)
    goto LAB_show;
  if (unk18 == 1) {
    Hide();
  }
  return;
LAB_show:
  if (unk18 == 0) {
    Show();
  }
  if (*(int *)&dt == unk50 && a0 == unk54) {
    return;
  }
  unk54 = a0;
  unk50 = *(int *)&dt;
  g_floatyBatchUpdateOffscreenIDs.push_back(
      reinterpret_cast<void *const &>(unk14));
  g_floatyBatchUpdateOffscreenTypes.push_back(*(unsigned int *)&a1);
  g_floatyBatchUpdateOffscreenXs.push_back(*(unsigned int *)&dt);
  g_floatyBatchUpdateOffscreenYs.push_back(*(unsigned int *)&a0);
}
