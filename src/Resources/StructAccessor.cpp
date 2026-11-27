#include "Data/StructAccessor.h"

namespace Data {
class StructAccessor;
}

namespace TlkString {
void *__cdecl ReadFromStruct(void *out, void *reader, int offset);
}

// From src/Resources/0x0062F0E0_Data_StructAccessor_ReadFieldNameSet.cpp
// FUNCTION: 0x0062F0E0
void *__cdecl Data::StructAccessor::ReadFieldNameSet(void *dst, void *accessor,
                                                     int offset) {
  volatile int flag = 0;
  TlkString::ReadFromStruct(dst, accessor, offset);
  return dst;
}
