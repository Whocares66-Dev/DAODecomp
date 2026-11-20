struct Obj;
struct ObjVT {
    void (__fastcall *f0)(Obj*);
    void (__fastcall *f1)(Obj*, int);
};
struct Obj { int unk0; int unk4; ObjVT* vt; };
struct Args { void* first; Obj** second; };

struct Target {
    int unk0;
    Obj* obj;
    void FUN_0090F830(void* p);
    // Assigns a new object, releasing the previous one.
    void Assign(Args* a);
};

// FUNCTION: 0x00922CB0
void Target::Assign(Args* a)
{
    FUN_0090F830(a->first);
    Obj** h = a->second;
    if (*h) {
        (*h)->vt->f0(*h);
    }
    if (obj) {
        obj->vt->f1(obj, 0);
    }
    obj = *h;
}
