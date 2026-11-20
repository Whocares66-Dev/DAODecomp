struct VTable1 { void* pad[16]; void* (__thiscall *method)(void*); };
struct Object1 { VTable1* vtable; };
struct VTable2 { void* pad[3]; void* (__thiscall *method)(void*, int); };
struct Object2 { VTable2* vtable; };
struct VTable3 { void* pad; void (__fastcall *method)(void*, int); };
struct Object3 { char pad[8]; VTable3* vtable; };
struct Data1 { char pad[0x74]; Object1* object; };
struct Data2 { char pad[0x18]; Data1* data; };
void __fastcall FUN_009AF210(Object3*);
// Obtains an object and invokes its initialization and virtual operation.
// FUNCTION: 0x00933150
void FUN_00933150(Data2* data) {
    char* p = (char*)data->data->object->vtable->method(data->data->object);
    Object2* q = (Object2*)(p + 0x10);
    Object3* result = (Object3*)q->vtable->method(q, 0x1a);
    if (result) {
        FUN_009AF210(result);
        result->vtable->method(result, 0);
    }
}
