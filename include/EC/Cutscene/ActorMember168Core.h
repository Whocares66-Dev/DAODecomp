#pragma once

#include <hash_map>
#include <list>
#include <stddef.h>
#include <vector>
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"

namespace EC {
namespace Cutscene {
// The list's end iterator fills the initial nine buckets. The list, bucket
// vector, mask and active bucket count are at 0x4, 0x10, 0x20 and 0x24.
class ActorMember168Core {
public:
  typedef std::pair<const ECBase::ECString,
                    Multithreading::SynchSafePointer<int> >
      Entry;
  typedef std::list<Entry> EntryList;
  typedef stdext::hash_map<ECBase::ECString,
                           Multithreading::SynchSafePointer<int> >
      Table;
  typedef std::vector<Table::_Myvec_value_type> BucketList;
  typedef std::less<ECBase::ECString> Compare;

  ActorMember168Core(const Compare &compare,
                     const EntryList::allocator_type &allocator); // 0x007DE460

  static __forceinline BucketList::value_type
  InitialBucket(const EntryList &entries) {
    return BucketList::value_type(entries.end());
  }

  Compare compare;
  EntryList entries;
  BucketList buckets;
  unsigned int mask;
  unsigned int bucketCount;
};
} // namespace Cutscene
} // namespace EC

typedef char EC__Cutscene__ActorMember168Core_size
    [sizeof(EC::Cutscene::ActorMember168Core) == 0x28 ? 1 : -1];

typedef char EC__Cutscene__ActorMember168Core_off_entries
    [offsetof(EC::Cutscene::ActorMember168Core, entries) == 0x4 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168Core_off_buckets
    [offsetof(EC::Cutscene::ActorMember168Core, buckets) == 0x10 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168Core_off_mask
    [offsetof(EC::Cutscene::ActorMember168Core, mask) == 0x20 ? 1 : -1];
typedef char EC__Cutscene__ActorMember168Core_off_bucketCount
    [offsetof(EC::Cutscene::ActorMember168Core, bucketCount) == 0x24 ? 1 : -1];

// VC8 uses these out-of-line container operations and sees the constructor
// body when ActorMember168 passes its empty comparator and allocator values.
typedef EC::Cutscene::ActorMember168Core::EntryList ActorLookupList;
typedef EC::Cutscene::ActorMember168Core::BucketList ActorLookupBuckets;
template <> ActorLookupList::_Nodeptr ActorLookupList::_Buynode();
template <> void ActorLookupList::clear();
template <>
void ActorLookupBuckets::_Construct_n(size_type, const value_type &);

__declspec(noinline) inline EC::Cutscene::ActorMember168Core::
    ActorMember168Core(const Compare &compare,
                       const EntryList::allocator_type &allocator)
    : compare(compare), entries(allocator), buckets(9, InitialBucket(entries)),
      mask(1), bucketCount(1) {}
