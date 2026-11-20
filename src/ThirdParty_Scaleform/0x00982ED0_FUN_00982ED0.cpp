// Candidate for 0x00982ED0 FUN_00982ED0. Check: python tools/daocheck.py <this file>

class GMemory { public: static void* __stdcall Alloc(unsigned int size); };

class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int data[3]; GRefCountBaseImpl(); };
struct GASValue0 { int data[3]; void FUN_00980E00(int value, int flag) throw(); };
class GASValueProperty : public GRefCountBaseImpl { public: virtual ~GASValueProperty(); GASValue0 value1; GASValue0 value2; GASValueProperty(int* param1, int* param2) throw(); static void* operator new(unsigned int n) throw() { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1] = 0x56471e89; ((int*)p)[2] = 0x9fe1234a; } return p; } };

__forceinline void* operator new(unsigned int, void* p) { __assume(p != 0); return p; }

// Sets this value to type 9 and makes it hold a new GASValueProperty built from the two arguments.
class GASValue {
public:
  unsigned char type;
  GASValueProperty* prop;
  GASValue(int* param1, int* param2);
};

// FUNCTION: 0x00982ED0
GASValue::GASValue(int* param1, int* param2) {
  type = 9;
  prop = new GASValueProperty(param1, param2);
}

