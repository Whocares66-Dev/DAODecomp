#pragma once

#include "ECBase/ECString.h"
#include "IdMap.h"
#include "StringMap.h"

namespace Multithreading {
class Mutex;
}

namespace Graphics {

// The process-wide registry of material parameter names and IDs.
class MaterialParameterNames
    : private StringMap<unsigned int, ECBase::ECString> {
public:
  unsigned int FindId(void *name);                       // 0x005067A0
  void *GetName(unsigned int id);                        // 0x00506870
  ~MaterialParameterNames();                             // 0x00506A00
  MaterialParameterNames();                              // 0x00506C60
  static MaterialParameterNames *Get();                  // 0x00506CD0
  unsigned int GetOrAddId(const ECBase::ECString &name); // 0x00506D40
  unsigned int GetOrAddId(void *name);

private:
  typedef StringMap<unsigned int, ECBase::ECString> NameMap;

  IdMap<ECBase::ECString> ids; // +0x48
  static Multithreading::Mutex s_mutex;
  static unsigned int s_nextId;
};

typedef char MaterialParameterNames_size[sizeof(MaterialParameterNames) == 0x90
                                             ? 1
                                             : -1];

} // namespace Graphics
