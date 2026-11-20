#include <string.h>
struct ListNode { ListNode* next; ListNode* prev; };
void __fastcall FUN_00438500(ListNode*);
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); };
struct FUN_004244C0_Class { void Init(); };
void FUN_00437B40();
struct FUN_00439350_Class;
typedef void (FUN_00439350_Class::*Method)(int, int);
struct FUN_00439350_Class { void FUN_00438C30(int, int); };
struct MethodStorage { int pad0[2]; int data[4]; MethodStorage(Method m) { memset(data, 0, sizeof(data)); memcpy(data, &m, sizeof(m)); } };
struct Callback { void (*fn)(); void* obj; int data[4]; Callback(void* p, Method m) { MethodStorage storage(m); memcpy(data, storage.data, sizeof(data)); fn = FUN_00437B40; obj = p; } };
struct Service2 { virtual void f0(); virtual void f4(); virtual void f8(void*, Callback*, int, int); };
struct Service { virtual Service2* Get(); virtual void f4(); virtual void f8(); virtual void fc(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(FeslFields*, void*, void**, int, int, int); };
struct Manager { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual Service* Get(); };
extern Manager* DAT_00C1D9E4;
// Resets a list, registers fields, and schedules a callback.
// FUNCTION: 0x00439350
void __fastcall FUN_00439350(char* self, void*, int arg) {
    ListNode* list = (ListNode*)(self + 0x80);
    FUN_00438500(list);
    list->next = list;
    list->prev = list;
    int buffer[64];
    FeslFields fields;
    fields.FUN_00424460((unsigned char*)buffer, 256);
    void* p = self + 4;
    DAT_00C1D9E4->Get()->f24(&fields, self + 0x68, &p, 1, arg, 0);
    Service2* service = DAT_00C1D9E4->Get()->Get();
    service->f8(&fields, &Callback(self, &FUN_00439350_Class::FUN_00438C30), 0, 10000);
    ((FUN_004244C0_Class*)&fields)->Init();
}


