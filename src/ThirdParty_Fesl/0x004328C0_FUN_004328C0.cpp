#include <string.h>
struct Entry { char pad0[0x80]; char code[12]; char value; };
struct List { virtual unsigned Count() = 0; virtual Entry* Get(unsigned) = 0; };
struct Data { char pad0[0x120]; char code[4]; char pad124[0x218]; char value; };
struct Context { List* list; char pad4[8]; Data* data; };
struct Message { int a, b; int c[32]; int d[8]; int e[256]; int f; int g; int code; int h; int i; };
struct Service { virtual void unused() = 0; virtual void Send(int, Message*) = 0; char pad4[0x78]; Context* context; };
struct FeslObject { int unk0; Service* service; void FUN_004328C0(const char*); };
// Copies a code, looks up its associated value, and sends an update.
// FUNCTION: 0x004328C0
void FeslObject::FUN_004328C0(const char* code) {
 Data* data = service->context->data;
 char* dst = data->code;
 if (!code) *dst = 0; else strncpy(dst, code, 4);
 List* list = service->context->list;
 for (unsigned i = 0; i < list->Count(); ++i) {
  Entry* entry = list->Get(i);
  if (strcmp(code, entry->code) == 0) { data->value = entry->value; break; }
 }
 Message msg;
 msg.a = 4; msg.b = 2; *(char*)&msg.c = 0; *(char*)&msg.d = 0; *(char*)&msg.e = 0; *(char*)&msg.f = 0;
 if (code) strncpy((char*)&msg.code, code, 4); else *(char*)&msg.code = 0;
 msg.g = 1; *(char*)&msg.h = 0; msg.i = 0;
 service->Send(10, &msg);
}

