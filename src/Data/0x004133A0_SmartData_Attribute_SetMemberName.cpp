// Candidate for 0x004133A0 SmartData::Attribute<...>::SetMemberName

#include "SmartData/ObserverNotification.h"
namespace std {
class wstring {
public:
  wstring &operator=(const wstring &other);
  int pad[7];
};
} // namespace std

class HashMapUIntToString {
public:
  unsigned char TryInsert(unsigned int *key, const std::wstring &text);
};

namespace SmartData {
class NamedMemberLookup {
public:
  static HashMapUIntToString s_memberNames;
};
class InternalStorage {};

template <class T, class L, class S, class N> class Attribute {
public:
  unsigned char SetMemberName(void *name, unsigned int key);
};
} // namespace SmartData

// FUNCTION: 0x004133A0
template <>
unsigned char SmartData::Attribute<
    int, SmartData::NamedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *name,
                                                    unsigned int key) {
  unsigned int k = key;
  return NamedMemberLookup::s_memberNames.TryInsert(&k, *(std::wstring *)name);
}
