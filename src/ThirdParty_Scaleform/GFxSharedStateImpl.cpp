#include "../../include/GFxSharedStateImpl.h"
void __fastcall FUN_009151B0(void*) throw();
#define lock (*(GLock*)((char*)this + 0x24))
#define unk10 (*(int*)((char*)this + 0x20))
#define parent (*(Parent**)((char*)this + 0x1c))
// From src/ThirdParty_Scaleform/0x009153A0_FUN_009153A0.cpp
// FUNCTION: 0x009153A0
GFxSharedStateImpl::GFxSharedStateImpl(int* p) throw() : unk24(0) {
    SetRefCountMode(1);
    if (p) ((void (__fastcall *)(int*))(*(int**)p[2]))(p);
    if (unk1C) ((void (__fastcall *)(int*, int))(((int**)unk1C.p[2])[1]))(unk1C, 0);
    unk1C.p = p;
}

// From src/ThirdParty_Scaleform/0x00915610_FUN_00915610.cpp
// FUNCTION: 0x00915610
void GFxSharedStateImpl::FUN_0090C2C0(unsigned key, void* value) {
    lock.Lock();
    void* saved = value;
    if (value) {
        void (**table)() = *(void (***)())((char*)value + 8);
        ((void (__thiscall *)(void*))table[0])(saved);
        void* temporary = saved;
        ((GFxSharedStateImpl*)&unk10)->FUN_009155A0(&temporary);
        table = *(void (***)())((char*)saved + 8);
        ((void (__fastcall *)(void*, int))table[1])(saved, 0);
    } else {
        ((GFxSharedStateImpl*)&unk10)->FUN_00915500(&key);
    }
    lock.Unlock();
}

#define table (*(HashTable*)((char*)this + 0x20))
// From src/ThirdParty_Scaleform/0x00915680_FUN_00915680.cpp
// FUNCTION: 0x00915680
HashObject* GFxSharedStateImpl::FUN_0090C2E0(int key) {
    lock.Lock();
    HashEntries* entries = table.entries;
    int savedKey = *(volatile int*)&key;
    if (entries) {
        int index = table.Find(&key, entries->mask & savedKey);
        if (index >= 0) {
            HashObject** node = &entries->nodes[index].object;
            if (node) {
                HashObject* object = *node;
                void (**vtable)() = *(void (***)())((char*)object + 8);
                ((void (__thiscall *)(HashObject*))vtable[0])(object);
                object = *node;
                lock.Unlock();
                return object;
            }
        }
    }
    lock.Unlock();
    if (parent) {
        return ((GFxSharedState*)((char*)parent + 16))->FUN_0090C2E0(savedKey);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00915710_FUN_00915710.cpp
// FUNCTION: 0x00915710
void GFxSharedStateImpl::FUN_0090C300(State** out, const int* keys, unsigned count) {
 bool missing = false;
 lock.Lock();
 for (unsigned i = 0; i < count; ++i) {
  if (!out[i]) {
   TableData* data = table.data;
   int index;
   Entry* entry;
   if (!data || (index = table.Find(&keys[i], data->mask & keys[i])) < 0 || !(entry = &data->entries[index])) missing = true;
   else { entry->state->ops->AddRef(entry->state); out[i] = entry->state; }
  }
 }
 lock.Unlock();
 if (missing) { Parent* p = parent; if (p) p->iface.Get(out, keys, count); }
}

// From src/ThirdParty_Scaleform/0x009157D0_FUN_009157D0.cpp
// FUNCTION: 0x009157D0
GFxSharedStateImpl::~GFxSharedStateImpl() throw() {



}

// FUNCTION: 0x00915420 [thunk]:GFxSharedStateImpl::`vector deleting destructor'
// FUNCTION: 0x00915430 [thunk]:GFxSharedStateImpl::`vector deleting destructor'
