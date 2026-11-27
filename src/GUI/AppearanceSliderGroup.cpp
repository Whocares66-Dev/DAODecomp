#include "GUI/AppearanceSliderGroup.h"

namespace {
__forceinline void RegisterMember(SmartData::IAttribute *attributes,
                                  const ECBase::ECString &name, void *member) {
  const unsigned int key = Crc32Wide(name.c_str(), name.size());
  attributes->AddMember(key, member);
  attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x007381D0
GUI::AppearanceSliderGroup::AppearanceSliderGroup(void *name)
    : attr58(*static_cast<LocString *>(name)), sub(true) {
  RegisterMember(this, L"Name", &attr58);
  RegisterMember(this, L"Enabled", &sub);
}

// FUNCTION: 0x00738360
GUI::AppearanceSliderGroup::~AppearanceSliderGroup() {}
