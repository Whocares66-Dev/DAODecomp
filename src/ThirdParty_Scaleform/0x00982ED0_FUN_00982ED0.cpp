// Candidate for 0x00982ED0 FUN_00982ED0. Check: python tools/daocheck.py <this file>

#include "GASValueProperty.h"  // verified class header (tools/adopt.py)
class GMemory { public: static void* __stdcall Alloc(unsigned int size); };

__forceinline void* operator new(unsigned int, void* p) { __assume(p != 0); return p; }

// Sets this value to type 9 and makes it hold a new GASValueProperty built from the two arguments.
class GASValueHolder {
public:
  unsigned char type;
  GASValueProperty* prop;
  GASValueHolder(int* param1, int* param2);
};

// FUNCTION: 0x00982ED0
GASValueHolder::GASValueHolder(int* param1, int* param2) {
  type = 9;
  void* p = GMemory::Alloc(sizeof(GASValueProperty));
  if (p) {
    ((int*)p)[1] = 0x56471e89;
    ((int*)p)[2] = 0x9fe1234a;
  }
  prop = p ? new(p) GASValueProperty(param1, param2) : 0;
}
