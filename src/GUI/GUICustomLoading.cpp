#include "GUI/GUICustomLoading.h"
#include "SmartData/TokenManager.h"

namespace {
__forceinline void RegisterMember(SmartData::IAttribute *attributes,
                                  const ECBase::ECString &name, void *member) {
  const unsigned int key = Crc32Wide(name.c_str(), name.size());
  attributes->AddMember(key, member);
  attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x007281D0
void GUI::GUICustomLoading::Close() {
  GUIScene::Close();
  GUICustomLoading_data.Set(L"");
}

// FUNCTION: 0x00728710
GUI::GUICustomLoading::~GUICustomLoading() {}

// FUNCTION: 0x00728BC0
GUI::GUICustomLoading::GUICustomLoading()
    : GUIScene(L"CustomLoading", L"load_custom", 8, 1, 0x10),
      GUICustomLoading_data(ECBase::ECString()) {
  SmartData::TokenManager::Get()->RegisterToken(L"GUICustomLoading", this);
  RegisterMember(this, L"LoadingImage", &GUICustomLoading_data);
}
