namespace Fesl {
class Allocator { public:
 static Allocator* GetInstance();
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void* Allocate(unsigned, int);
};
}
namespace Physics { class MemoryReadStream { public: void vfunction8(const char*); }; }
struct FeslStorage { char* begin; char* end; char* capacity; Physics::MemoryReadStream alloc; FeslStorage* FUN_0042A250(char*, char*); };
struct List { FeslStorage** first; FeslStorage** last; FeslStorage** end; Physics::MemoryReadStream alloc; void FUN_00434ED0(FeslStorage**, FeslStorage**); };
void __fastcall FUN_00433890(List**);
extern char DAT_00C1DA14[];
extern char DAT_00C1DA15[];
// Copies a string into a newly allocated entry and appends it to the list.
// FUNCTION: 0x004361C0
void __fastcall FUN_004361C0(List** self, int unused, FeslStorage* source) {
 if (!*self) {
  FUN_00433890(self);
  if (!*self) {
   List* newList = (List*)Fesl::Allocator::GetInstance()->Allocate(16, 0);
   *self = newList;
   if (newList) {
    newList->first = 0; newList->last = 0; newList->end = 0;
    newList->alloc.vfunction8("EASTL vector");
   }
  }
 }
 FeslStorage* entry = (FeslStorage*)Fesl::Allocator::GetInstance()->Allocate(16, 0);
 FeslStorage* volatile copy = entry;
 if (entry) {
  entry->begin = 0; entry->end = 0; entry->capacity = 0;
  entry->alloc.vfunction8("EASTL basic_string");
  entry->begin = DAT_00C1DA14; entry->end = DAT_00C1DA14; entry->capacity = DAT_00C1DA15;
 }
 if (source != entry) entry->FUN_0042A250(source->begin, source->end);
 List* list = *self;
 if (list->last < list->end) {
  FeslStorage** p = list->last++;
  if (p) *p = entry;
 } else { list->FUN_00434ED0(list->last, (FeslStorage**)&copy); }
}


