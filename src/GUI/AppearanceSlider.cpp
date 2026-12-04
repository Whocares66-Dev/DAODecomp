#include "GUI/AppearanceSlider.h"

// Defined in src/Data/Attribute.cpp (0x00735950, COMDAT pick any).
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::Attribute(const float &) throw();

namespace
{
__forceinline void RegisterGroup(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member,
                                 unsigned int &key)
{
    key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x00737460
GUI::AppearanceSlider<float>::AppearanceSlider(unsigned int group, const TlkString *name, float value, bool integral,
                                               float min, float max)
    : attr58(reinterpret_cast<const unsigned char &>(group)), attr68(*static_cast<const LocString *>(name)),
      attr9c(value), attrb0(min), attrc0(max), attrd0(reinterpret_cast<bool &>(group) = true), attre0(integral)
{
    RegisterGroup(this, L"Group", &attr58, group);
    RegisterMember(this, L"Name", &attr68);
    RegisterMember(this, L"Value", &attr9c);
    RegisterMember(this, L"Min", &attrb0);
    RegisterMember(this, L"Max", &attrc0);
    RegisterMember(this, L"Enabled", &attrd0);
    RegisterMember(this, L"Integral", &attre0);
}

// FUNCTION: 0x00737820
GUI::AppearanceSlider<float>::~AppearanceSlider()
{
}
