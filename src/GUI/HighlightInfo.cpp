#include "GUI/HighlightInfo.h"

namespace {
__forceinline void RegisterMember(SmartData::IAttribute *attributes,
                                  const ECBase::ECString &name, void *member) {
  const unsigned int key = Crc32Wide(name.c_str(), name.size());
  attributes->AddMember(key, member);
  attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x0060E840
GUI::HighlightInfo::HighlightInfo() : attrBool58(false), attrInt68(0) {
  RegisterMember(this, L"Highlight", &attrBool58);
  RegisterMember(this, L"HighlightArg", &attrInt68);
}

// FUNCTION: 0x0060E9C0
GUI::HighlightInfo::~HighlightInfo() {}
