#include <vector>
#include <algorithm>
namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template <class T, class Lookup, class Storage, class Notification>
struct Attribute {
  int unk0, unk4, unk8, unkC;
  bool operator==(const Attribute &) const;
};
} // namespace SmartData
typedef SmartData::Attribute<short, SmartData::NoMemberLookup,
                             SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AbilityHeader;
class MinimizedAbilityHeaderList : public std::vector<AbilityHeader> {
public:
  int IndexOf(AbilityHeader *entry);
};
// FUNCTION: 0x006AE450
int MinimizedAbilityHeaderList::IndexOf(AbilityHeader *entry) {
  std::vector<AbilityHeader>::iterator it = std::find(begin(), end(), *entry);
  if (it == end())
    return -1;
  return it - begin();
}
