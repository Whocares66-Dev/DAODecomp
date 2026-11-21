#include <string.h>
namespace Physics { struct MemoryReadStream { const char* vfunction8(const char*); void* FUN_0041CE80(unsigned, int); void FUN_0041CEC0(void*, int); }; }
struct Stub { unsigned GetDword_0x20(); };
struct FeslTagHolder { void* data; int index; int count; FeslTagHolder* FUN_00421AE0(void*); bool FUN_00421B20(char*, int); };
struct List;
struct FeslStorage; struct FeslState { int unk0; List* list; void FUN_00436160(int); void FUN_004361C0(FeslStorage*); };
#pragma pack(push,1)
struct FeslStorage { char* begin; char* end; char* capacity; Physics::MemoryReadStream alloc; };
#pragma pack(pop)
struct FeslContext { char pad[8]; FeslState* state; };
struct FeslConnection { void FUN_00438090(void (__thiscall *)(void*, int), int);  char pad[0x30]; int callbacks[16]; int* callbackPtr; char pad74[8]; FeslContext* context; };
struct FeslResponse { int unk0; FeslConnection* connection; };
namespace Fesl { struct Debug { static Debug* GetInstance(); virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void log(int, const char*, ...); }; }
void __fastcall FUN_00433890(List**);
void __fastcall FUN_004361C0(List**, int, FeslStorage*);
void* __stdcall FUN_0041CE80(unsigned, int);
void __stdcall FUN_0041CEC0(void*, int);
typedef void (__thiscall *Callback)(void*, int);
void __fastcall FUN_00438090(int*, int, Callback, int);
void __fastcall FUN_004320A0(void*, int, int);
extern char DAT_00C1DA14[], DAT_00C1DA15[];
extern const char DAT_00AE54D0[];
// Reads persona strings and notifies registered callbacks.
// FUNCTION: 0x00436410
void __fastcall FUN_00436410(FeslResponse* self, int, Stub* input, int unused) {
 FeslTagHolder tags; tags.FUN_00421AE0(input);
 FeslState* state = self->connection->context->state;
 unsigned error = input->GetDword_0x20();
 if (error) {
  Fesl::Debug::GetInstance()->log(0x80, DAT_00AE54D0, error);
  FUN_00433890(&state->list);
 } else {
  int count = 0; int bufferWords[64]; char* buffer = (char*)bufferWords;
  while (tags.FUN_00421B20(buffer, 256)) ++count;
  ((FeslState*)&state->list)->FUN_00436160(count);
  tags.index = 0;
  while (tags.FUN_00421B20(buffer, 256)) {
   Physics::MemoryReadStream temp; FeslStorage storage;
   const char* name = temp.vfunction8("EASTL basic_string");
   storage.begin = 0; storage.end = 0; storage.capacity = 0; storage.alloc.vfunction8(name);
   char* finish = buffer + strlen(buffer); unsigned length = finish-buffer; unsigned n = length+1;
   if (n > 1) { storage.end = (char*)storage.alloc.FUN_0041CE80(n, 0); storage.capacity = storage.end+n; }
   else { storage.end = DAT_00C1DA14; storage.capacity = DAT_00C1DA15; }
   storage.begin = storage.end;
   char* dst = storage.begin; memmove(dst, buffer, length); storage.end = finish + (dst-buffer); *storage.end = 0;
   ((FeslState*)&state->list)->FUN_004361C0(&storage);
   if (storage.capacity-storage.begin > 1 && storage.begin) storage.alloc.FUN_0041CEC0(storage.begin, storage.capacity-storage.begin);
  }
 }
 int* callbacks = self->connection->callbackPtr;
 if (!callbacks) callbacks = self->connection->callbacks;
 ((FeslConnection*)callbacks)->FUN_00438090((Callback)FUN_004320A0, (int)state);
}





