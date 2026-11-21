extern "C" int __cdecl printf(const char*, ...);
struct FeslBuffer { char pad[0x414]; int error; };
class FeslBufferOwner { public: int unk0; FeslBuffer* unk4; void FUN_00436AE0(unsigned short*); void FUN_00436DE0(char*, int); };
extern void** DAT_00C1D9E0;
typedef int (__thiscall *Size)(void*);
typedef char* (__thiscall *Alloc)(void**, int, int);
typedef void (__thiscall *Free)(void**, char*, int);
typedef void (__thiscall *Insert)(void*, char*, char*);
// Reads pairs of strings and inserts them into the object.
// FUNCTION: 0x0041D080
int __fastcall FUN_0041D080(void* self, void*, FeslBufferOwner* in) {
 unsigned short count = 0;
 in->FUN_00436AE0(&count);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void** allocator = DAT_00C1D9E0;
 char* key = ((Alloc*)(*allocator))[7](allocator, ((Size)(*(void***)self)[6])(self), 2);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 allocator = DAT_00C1D9E0;
 char* value = ((Alloc*)(*allocator))[7](allocator, ((Size)(*(void***)self)[7])(self), 2);
 for (unsigned short i=0; i<count; ++i) {
  in->FUN_00436DE0(key, ((Size)(*(void***)self)[6])(self));
  in->FUN_00436DE0(value, ((Size)(*(void***)self)[7])(self));
  ((Insert)(*(void***)self)[9])(self,key,value);
 }
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 ((Free*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0,key,2);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 ((Free*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0,value,2);
 return in->unk4->error;
}

