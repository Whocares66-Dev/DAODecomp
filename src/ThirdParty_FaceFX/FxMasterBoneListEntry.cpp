#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxMasterBoneListEntry.h"
#include <new>

namespace OC3Ent {
namespace Face {

FxArchive &SerializeQuaternion(FxArchive &archive, float *values);

template <> __forceinline FxArray<FxMasterBonePose>::~FxArray() { Clear(); }

// FUNCTION: 0x00A186E0
void FUN_00A186E0(FxMasterBonePose *storage) { new (storage) FxMasterBonePose; }

// FUNCTION: 0x00A18740
void ConstructMasterBonePose(FxMasterBonePose *destination,
                             const FxMasterBonePose *source) {
  new (destination) FxMasterBonePose(*source);
}

// FUNCTION: 0x00A18D60
FxMasterBoneListEntry::FxMasterBoneListEntry(const FxBone &source)
    : bone(source),
      inverseRotation(FxMasterBoneRotation::Inverse(source.field14)),
      index(0x7fffffff), defaultWeight(1.0f), weight(1.0f), poses(0) {}

// FUNCTION: 0x00A18E00
inline FxMasterBoneListEntry::~FxMasterBoneListEntry() {}

// FUNCTION: 0x00A18E60
FxMasterBoneListEntry::FxMasterBoneListEntry(const FxMasterBoneListEntry &other)
    : bone(other.bone), inverseRotation(other.inverseRotation),
      index(other.index), defaultWeight(other.defaultWeight),
      weight(other.weight), poses(other.poses) {}

// FUNCTION: 0x00A18EF0
FxMasterBoneListEntry::FxMasterBoneListEntry()
    : inverseRotation(), index(0x7fffffff), defaultWeight(1.0f), weight(1.0f),
      poses(0) {}

// FUNCTION: 0x00A192E0
void FUN_00A192E0(FxArchive &archive, FxMasterBoneListEntry &entry) {
  if (archive.GetArchiveVersion() < 1700 && archive.IsLoading()) {
    int version = 2;
    archive.FUN_00A0E2E0(reinterpret_cast<unsigned short &>(version));
  }
  FxBone *bone = &entry.bone;
  bone->Serialize(archive);
  entry.poses.Serialize(SerializeQuaternion(archive, &entry.inverseRotation.w)
                            .FUN_00A0E350(entry.index)
                            .FUN_00A0E3C0(entry.defaultWeight));
}

// FUNCTION: 0x00A193A0
void CopyConstructMasterBoneEntry(FxMasterBoneListEntry *destination,
                                  const FxMasterBoneListEntry *source) {
  new (destination) FxMasterBoneListEntry(*source);
}

// FUNCTION: 0x00A193F0
void FUN_00A193F0(FxMasterBoneListEntry *storage) {
  new (storage) FxMasterBoneListEntry;
}

// FUNCTION: 0x00A19440
void DestroyMasterBoneEntries(FxMasterBoneListEntry *first,
                              FxMasterBoneListEntry *end) {
  while (first != end) {
    FxMasterBoneListEntry *next = first + 1;
    if (first) {
      first->~FxMasterBoneListEntry();
      ++first;
    } else {
      first = next;
    }
  }
}

} // namespace Face
} // namespace OC3Ent
