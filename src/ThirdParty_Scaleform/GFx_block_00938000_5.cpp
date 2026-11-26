
struct Key { int unk0; int unk4; int unk8; int unkC; unsigned hash; };
struct Buckets { int unk0; unsigned mask; };
struct FindResult { void* table; int index; };
struct Table {
    Buckets* buckets;
    int FUN_009350E0(Key** key, unsigned index);
    FindResult* FUN_00938760(FindResult* out, Key** key);
    // Finds a key; returns the table and index, or nulls.
    FindResult FUN_00938EC0(Key** key, bool flag);
};

struct Value { unsigned char type; int data[3]; void FUN_00983360(); void FUN_00983480(const Value*); };
struct FUN_00939AB0Class;
struct Handler {
 virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC();
 virtual void set(FUN_00939AB0Class*, void*, Value*, bool*);
 virtual void f14();
 virtual bool get(FUN_00939AB0Class*, void*, Value*);
};
struct Holder09333B0 { char* ptr; unsigned char flag; char pad[7]; char* GetOffset(); };
struct List { Holder09333B0* entries; int count; };
struct Context { char pad[0x6c]; Handler handler; };
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct FUN_00939AB0Class { char pad[0x74]; Context* context; Value* FUN_009391B0(void*); void FUN_00939AB0(void*, Value*, List*); };
// Searches handlers and falls back to the object's stored value or default handler.

class GASObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual int vf34(int a);
};
class GASSuperObject {
    char pad0[0x20];
    GASObject* unk20;
public:
    int vfunction14(int a);
};
// Forwards an argument through the object at +0x20 and its interface at +0x10.

typedef void (__thiscall *FirstCallback)(void*);
typedef void (__fastcall *SecondCallback)(void*, int);
struct Callbacks { FirstCallback first; SecondCallback second; };
struct Payload { void FUN_00939BB0(unsigned*, int, bool); };
struct Entry { int pad[2]; Callbacks* functions; int padC; Payload payload; };
struct State { char pad[0x7c]; unsigned char flag; char pad7D[0x5b]; Entry** entries; unsigned count; };
// Invokes callbacks around processing the last entry, if present.

// From src/ThirdParty_Scaleform/0x00938EC0_FUN_00938EC0.cpp
// FUNCTION: 0x00938EC0
FindResult Table::FUN_00938EC0(Key** key, bool flag) {
    FindResult local;
    FindResult* p;
    if (flag) {
        if (buckets != 0) {
            int idx = FUN_009350E0(key, (*key)->hash & buckets->mask);
            if (idx >= 0) {
                local.table = this;
                local.index = idx;
                p = &local;
                goto done;
            }
        }
        local.table = 0;
        local.index = 0;
        p = &local;
    } else {
        p = FUN_00938760(&local, key);
    }
done:
    return *p;
}

// From src/ThirdParty_Scaleform/0x00939AB0_FUN_00939AB0.cpp
// FUNCTION: 0x00939AB0
void FUN_00939AB0Class::FUN_00939AB0(void* key, Value* value, List* list) {
 if (list) {
  for (int i = list->count - 1; i >= 0; --i) {
   Handler* handler = (Handler*)list->entries[i].GetOffset();
   Value temp; temp.type = 0;
   if (handler) {
    if (handler->get(this, key, &temp)) {
     bool result = false;
     handler->set(this, key, value, &result);
     if (temp.type >= 5) temp.FUN_00983360();
     return;
    }
    if (temp.type >= 5) temp.FUN_00983360();
   }
  }
 }
 Value* found = FUN_009391B0(key);
 if (found) found->FUN_00983480(value);
 else { bool result = false; context->handler.set(this, key, value, &result); }
}

// From src/ThirdParty_Scaleform/0x00939D10_FUN_00939D10.cpp
// FUNCTION: 0x00939D10
int GASSuperObject::vfunction14(int a) {
    return ((GASObject*)((char*)unk20 + 0x10))->vf34(a);
}

// From src/ThirdParty_Scaleform/0x0093A830_FUN_0093A830.cpp
// FUNCTION: 0x0093A830
void __fastcall FUN_0093A830(State* self, void*, unsigned* arg1, int arg2)
{
    Entry** slot = self->entries + self->count - 1;
    if (*slot) (*slot)->functions->first(*slot);
    Entry* entry = *slot;
    if (entry) {
        entry->payload.FUN_00939BB0(arg1, arg2, self->flag > 6);
        entry->functions->second(entry, 0);
    }
}
