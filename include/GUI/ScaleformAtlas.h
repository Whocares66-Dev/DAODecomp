#pragma once
#include <stddef.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "StringMap.h"

// DefaultHashMap<std::wstring, GUI::AtlasEntry>::DefaultHashMap is at
// 0x00523710; ~DefaultHashMap is at 0x00519760.
template <class K, class V> class DefaultHashMap : public StringMap<V, K> {
public:
  DefaultHashMap(V defaultValue);
  ~DefaultHashMap();
};

namespace GUI {

struct AtlasEntry {
  int index;
  float u0, v0, u1, v1;
  AtlasEntry() {}
  AtlasEntry(int i, float a, float b, float c, float d)
      : index(i), u0(a), v0(b), u1(c), v1(d) {}
};

struct AtlasInfo {
  ECBase::ECString texture;
  float u0, v0, u1, v1;
};

class ScaleformAtlas {
public:
  ScaleformAtlas();                                        // 0x005237A0
  ~ScaleformAtlas();                                       // 0x00523630
  bool LoadAtlasFile(const ECBase::ECString &xmlName);     // 0x005234E0
  ECBase::ECDynArray<ECBase::ECString> *GetTextureNames(); // 0x00523570
  AtlasInfo Find(const ECBase::ECString &name);            // 0x00523580
  void Clear();                                            // 0x00523830

  DefaultHashMap<ECBase::ECString, AtlasEntry> entries; // +0x00
  ECBase::ECDynArray<ECBase::ECString> textureNames;    // +0x58
};

} // namespace GUI

typedef char ScaleformAtlas_size[sizeof(GUI::ScaleformAtlas) == 0x68 ? 1 : -1];
typedef char
    ScaleformAtlas_offsets[(offsetof(GUI::ScaleformAtlas, entries) == 0x00 &&
                            offsetof(GUI::ScaleformAtlas, textureNames) == 0x58)
                               ? 1
                               : -1];
typedef char AtlasEntry_size[sizeof(GUI::AtlasEntry) == 0x14 ? 1 : -1];
typedef char AtlasInfo_size[sizeof(GUI::AtlasInfo) == 0x2C ? 1 : -1];
