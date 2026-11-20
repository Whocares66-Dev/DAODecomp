struct Object {
    virtual void f0();
    virtual void AddRef(int);
    virtual void Release(int);
    virtual void fC();
    virtual int Get(int);
};
struct Pair { Object* object; int value; Pair(const Pair& p) throw() { if (p.object) p.object->AddRef(p.value); object = p.object; value = p.value; } ~Pair() throw() { if (object) object->Release(value); } };
struct Source { virtual void f0(); virtual Pair Get() throw(); };
struct Argument { int kind; Source* source; };
// Obtains a reference from an argument, reads its value, and releases it.
// FUNCTION: 0x0090B1A0
int __stdcall FUN_0090B1A0(Argument* arg) throw() {
    Pair ref = !arg->kind ? arg->source->Get() : *(Pair*)((char*)arg->source + 0x1c);
    if (ref.object) return ref.object->Get(ref.value);
    return 0;
}

