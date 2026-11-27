#include "SmartData/TokenManager.h"
#include "GUI/GUILoading.h"

namespace {
__forceinline void RegisterMember(SmartData::IAttribute *attributes,
                                  const ECBase::ECString &name, void *member) {
  const unsigned int key = Crc32Wide(name.c_str(), name.size());
  attributes->AddMember(key, member);
  attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x00728570
GUI::GUILoading::~GUILoading() {}

// From src/GUI/0x00728690_GUI_GUILoading_GUILoading_constGUILoading.cpp

// FUNCTION: 0x00728690
GUI::GUILoading::GUILoading(const GUILoading &other)
    : GUIScene(other), GUILoading_data(other.GUILoading_data) {}

// From src/GUI/0x00728850_GUI_GUILoading_Clone.cpp

// FUNCTION: 0x00728850
SmartData::SmartObject *GUI::GUILoading::Clone() {
  return new GUILoading(*this);
}

// FUNCTION: 0x007289F0
GUI::GUILoading::GUILoading()
    : GUIScene(L"Loading", L"load_town", 8, 5, 0x10),
      GUILoading_data(LocString()) {
  SmartData::TokenManager::Get()->RegisterToken(L"GUILoading", this);
  RegisterMember(this, L"LoadingText", &GUILoading_data);
}
