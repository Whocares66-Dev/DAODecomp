namespace OC3Ent { class Face { public: static void FxFree(void*, unsigned); }; }
class Stub { public: unsigned GetDword_0x10(); };
struct Object { virtual Stub* GetType(); virtual void unused(); virtual void Destroy(int); };
struct State;
void __fastcall FUN_00A1B690(State*);
void FUN_00A15960(int, int);
struct Container { int unk0; Object** volatile objects; volatile unsigned capacity; volatile unsigned count; State* state; char* volatile entries; volatile unsigned entryCapacity; volatile unsigned entryCount; };
// Releases the contained objects, state, and entry buffers.
// FUNCTION: 0x00A163A0
void __fastcall FUN_00A163A0(Container* p) {
    unsigned count = p->count;
    for (unsigned i = 0; i < count; ++i) {
        Object* object = p->objects[i];
        unsigned size = object->GetType()->GetDword_0x10();
        object->Destroy(0);
        OC3Ent::Face::FxFree(object, size);
    }
    Object** objects = p->objects;
    p->objects = 0;
    unsigned capacity = p->capacity;
    p->capacity = 0;
    p->count = 0;
    OC3Ent::Face::FxFree(objects, capacity * 4);
    if (p->state) FUN_00A1B690(p->state);
    char* entries = p->entries;
    p->entries = 0;
    unsigned entryCapacity = p->entryCapacity;
    p->entryCapacity = 0;
    unsigned entryCount = p->entryCount;
    p->entryCount = 0;
    FUN_00A15960((int)entries, (int)(entries + entryCount * 16));
    OC3Ent::Face::FxFree(entries, entryCapacity * 16);
}

