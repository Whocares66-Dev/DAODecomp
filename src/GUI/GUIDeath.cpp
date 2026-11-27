#include "SmartData/TokenManager.h"
#include "GUI/GUIDeath.h"

namespace {
__forceinline void RegisterMember(SmartData::IAttribute *attributes,
                                  const ECBase::ECString &name, void *member) {
  const unsigned int key = Crc32Wide(name.c_str(), name.size());
  attributes->AddMember(key, member);
  attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x0072E250
void GUI::GUIDeath::Close() {
  GUIScene::Close();
  deathHint.Set(LocString());
}

// From src/GUI/0x0072E2C0_GUI_GUIDeath_GUIDeath.cpp

// FUNCTION: 0x0072E2C0
GUI::GUIDeath::~GUIDeath() {}

// From src/GUI/0x0072E3E0_GUI_GUIDeath_GUIDeath_constGUIDeath.cpp

// FUNCTION: 0x0072E3E0
GUI::GUIDeath::GUIDeath(const GUIDeath &other)
    : GUIScene(other), deathHint(other.deathHint) {}

// From src/GUI/0x0072E460_GUI_GUIDeath_Clone.cpp

// FUNCTION: 0x0072E460
SmartData::SmartObject *GUI::GUIDeath::Clone() { return new GUIDeath(*this); }

// FUNCTION: 0x0072E4F0
GUI::GUIDeath::GUIDeath()
    : GUIScene(L"DeathScreen", L"DeathScreen", 5, 0, 0),
      deathHint(LocString()) {
  SmartData::TokenManager::Get()->RegisterToken(L"GUIDeath", this);
  RegisterMember(this, L"DeathHint", &deathHint);
}
