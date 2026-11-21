extern "C" int __cdecl printf(const char*, ...);
class FeslObject { public: void FUN_00436AA0(unsigned short); };
class FeslUnknown { public: void FUN_00436E40(const char*); };
extern void** DAT_00C1D9E0;
typedef unsigned (__thiscall *V0)(void*);
typedef unsigned (__thiscall *V1)(void*);
typedef char* (__thiscall *Alloc)(void**, unsigned, int);
typedef void (__thiscall *Free)(void**, char*, int);
typedef bool (__thiscall *Next)(void*, unsigned*, char*, unsigned);
typedef void (__thiscall *Read)(void*, char*, char*, unsigned);
// Copies key/value entries into the destination object.
// FUNCTION: 0x0041CF20
int __fastcall FUN_0041CF20(void* self, void*, FeslObject* out) {

 out->FUN_00436AA0(((V0)(*(void***)self)[4])(self));
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void** allocator = DAT_00C1D9E0;
 char* key = ((Alloc*)(*allocator))[7](allocator, ((V1)(*(void***)self)[6])(self), 2);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 allocator = DAT_00C1D9E0;
 char* value = ((Alloc*)(*allocator))[7](allocator, ((V1)(*(void***)self)[7])(self), 2);
 unsigned it = ((V1)(*(void***)self)[18])(self);
 while (((Next)(*(void***)self)[19])(self, &it, key, ((V1)(*(void***)self)[6])(self))) {
   ((FeslUnknown*)out)->FUN_00436E40(key);
   ((Read)(*(void***)self)[8])(self, key, value, ((V1)(*(void***)self)[7])(self));
   ((FeslUnknown*)out)->FUN_00436E40(value);
 }
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 ((Free*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0,key,2);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 ((Free*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0,value,2);
 return *(int*)(*(char**)((char*)out+4)+0x414);
}


