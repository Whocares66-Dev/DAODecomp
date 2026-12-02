#include "GUI/GUICustomLoading.h"
#include "SmartData/TokenManager.h"

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x007281D0
void GUI::GUICustomLoading::Close()
{
    GUIScene::Close();
    GUICustomLoading_data.Set(L"");
}
