class GMemory { public: static void __stdcall Free(void*); };
struct Value { unsigned char type; char pad[15]; void FUN_00983360(); };
struct Values { Value values[4]; __forceinline ~Values() throw() { int i=4; Value* p = values + i; --i; do { --p; if (p->type >= 5) p->FUN_00983360(); } while (--i >= 0); } };
struct SingleValue { Value value; __forceinline ~SingleValue() throw() { if (value.type >= 5) value.FUN_00983360(); } };
struct GFxArrayData { void* data; int size, capacity; void FUN_00924320(unsigned); __forceinline ~GFxArrayData() throw() { FUN_00924320(0); if (data) GMemory::Free(data); } };
struct Entry { int a,b,c; };
template<class T> struct GArrayDataBase { T* data; int size, capacity; void FUN_00934B50(unsigned); __forceinline ~GArrayDataBase() throw() { FUN_00934B50(0); if (data) GMemory::Free(data); } };
struct Data { void* data; int size, capacity; void FUN_00951840(unsigned); __forceinline ~Data() throw() { FUN_00951840(0); if (data) GMemory::Free(data); } };
struct State { char pad[0x1c]; void FUN_0096BCD0(); __forceinline ~State() throw() { FUN_0096BCD0(); } };
struct FUN_00936CD0_Class { char pad[0x20]; void FUN_0096BC60(); __forceinline ~FUN_00936CD0_Class() throw() { FUN_0096BC60(); } };
struct Array { void* data; int size, capacity; void FUN_00936DD0(unsigned); __forceinline ~Array() throw() { FUN_00936DD0(0); if (data) GMemory::Free(data); } };
template<class T> struct GFxLogBase { virtual ~GFxLogBase() throw() {} };
struct GASEnvironment : GFxLogBase<GASEnvironment> { char pad[4]; FUN_00936CD0_Class stack; Values values; GFxArrayData array; char pad74[0x10]; State state; char pada0[8]; Array other; GArrayDataBase<Entry> entries; SingleValue value; char padd0[8]; Data data; ~GASEnvironment() throw(); };
// Destroys the environment and releases its arrays and values.
// FUNCTION: 0x0096C7F0
GASEnvironment::~GASEnvironment() throw() {}



