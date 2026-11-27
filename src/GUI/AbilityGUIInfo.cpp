#include "AbilityGUIInfo.h"

namespace {
__forceinline void RegisterMember(SmartData::IAttribute *attributes,
                                  const ECBase::ECString &name, void *member) {
  const unsigned int key = Crc32Wide(name.c_str(), name.size());
  attributes->AddMember(key, member);
  attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x0075AC60
AbilityGUIInfo::~AbilityGUIInfo() {}

// FUNCTION: 0x0075B940
AbilityGUIInfo::AbilityGUIInfo()
    : attr58(0), attr68(0), attr78(0), attr88(0), attr98(0) {
  RegisterMember(this, L"AbilityTemplate", &attr58);
  RegisterMember(this, L"Row", &attr68);
  RegisterMember(this, L"Column", &attr78);
  RegisterMember(this, L"DisplayState", &attr88);
  RegisterMember(this, L"AbilityInstance", &attr98);
}
