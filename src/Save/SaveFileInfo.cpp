#include "SaveFileInfo.h"

// FUNCTION: 0x006CBB00
SaveFileInfo::~SaveFileInfo() {}

static __forceinline void RegisterSaveMember(SaveFileInfo &info,
                                             const ECBase::ECString &name,
                                             SmartData::IAttribute *member,
                                             int &id) {
  id = Crc32Wide(name.c_str(), name.size());
  info.AddMember(id, member);
  info.SetMemberName((void *)&name, id);
}

// FUNCTION: 0x006CCA00
SaveFileInfo::SaveFileInfo(int slotValue, int saveTypeValue, unsigned int low,
                           unsigned int high,
                           const ECBase::ECString &screenshotValue)
    : keyLow(low), keyHigh(high), slot(slotValue),
      saveType((slotValue = saveTypeValue, slotValue)), name(),
      classID((slotValue = 0, slotValue)), area(), story(),
      screenshot(screenshotValue), timePlayed(), lastPlayed() {
  RegisterSaveMember(*this, L"Slot", &slot, slotValue);
  AddNamedMember(L"SaveType", &saveType);
  AddNamedMember(L"Name", &name);
  AddNamedMember(L"ClassID", &classID);
  AddNamedMember(L"Area", &area);
  AddNamedMember(L"Story", &story);
  AddNamedMember(L"Screenshot", &screenshot);
  AddNamedMember(L"TimePlayed", &timePlayed);
  AddNamedMember(L"LastPlayed", &lastPlayed);
}
