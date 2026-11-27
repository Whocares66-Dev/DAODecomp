#include "Resource.h"
#include "ECBase/ECString.h"

// From src/Resources/0x004CC430_Resource_Resource.cpp
// FUNCTION: 0x004CC430
Resource::Resource(const Resource &other) : name(other.name) {
  source = other.source;
  bytes = other.bytes;
  request = other.request;
  offset = other.offset;
  fileSize = other.fileSize;
  length = other.length;
  state = other.state;
  referenceCount = other.referenceCount;
  unk3A = other.unk3A;
  unk3B = other.unk3B;
  borrowed = other.borrowed;
  read = other.read;
}

// From src/Resources/0x004CEB90_Resource_SetName.cpp
// FUNCTION: 0x004CEB90
void Resource::SetName(ECBase::ECString *n) { name = n->ToLowerAscii(); }

// From src/Resources/0x004E6550_Resource_ReplaceBufferIfValid.cpp
// FUNCTION: 0x004E6550
bool __stdcall Resource::ReplaceBufferIfValid(Resource *resource,
                                              unsigned int a, unsigned int b,
                                              unsigned int c) {
  if (resource != 0) {
    return resource->ReplaceBuffer(a, b, (void *)c);
  }
  return false;
}
