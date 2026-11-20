typedef struct { void* unk0; bool (__thiscall *test)(void*); } InterfaceVtable;
typedef struct { InterfaceVtable* vtable; } Interface;
typedef struct { void* unk0; void (__thiscall *invoke)(void*, int, int, int*); } HandlerVtable;
typedef struct { HandlerVtable* vtable; } Handler;
typedef struct { void* unk[35]; Handler* (__thiscall *get)(void*); } ObjectVtable;
typedef struct { ObjectVtable* vtable; int unk4[3]; Interface iface; } Object;
// Checks an interface and dispatches event 0x21 through its handler.
// FUNCTION: 0x00922C50
void FUN_00922C50(Interface* iface, int arg, int value)
{
    Object* obj = iface ? (Object*)((char*)iface - 16) : 0;
    Interface* p = &obj->iface;
    Object* obj2 = p ? (Object*)((char*)p - 16) : 0;
    if (obj2->iface.vtable->test(&obj2->iface)) {
        Handler* handler = obj->vtable->get(obj);
        if (handler) handler->vtable->invoke(handler, 0x21, arg, &value);
    }
}
