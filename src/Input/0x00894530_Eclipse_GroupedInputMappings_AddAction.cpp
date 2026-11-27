#include "Eclipse/GroupedInputMappings.h"
#include "LocString.h"

// FUNCTION: 0x00894530
void Eclipse::GroupedInputMappings::AddAction(const ECBase::ECString &key,
                                              const LocString &desc, bool valid,
                                              bool hidden) {
  SmartData::IAttribute &members = attrMap;
  ECBase::ECString *name = const_cast<ECBase::ECString *>(&key);
  if (!static_cast<unsigned char>(
          members.HasMember(members.GetMemberId(name)))) {
    actions.Add(
        new GroupedInputs(key, const_cast<LocString *>(&desc), valid, hidden));
    SmartData::IAttribute *member =
        static_cast<SmartData::IAttribute *>(actions.Back());
    unsigned int crc = Crc32Wide(name->c_str(), name->size());
    members.AddMember(crc, member);
    members.SetMemberName(name, crc);
  }
}
