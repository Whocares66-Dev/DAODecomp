
struct Value {
    unsigned key;
    int unk4;
    int unk8;
    void FUN_00980C30(unsigned char value);
};
struct Variant { char type; char pad1[3]; Value value; };
struct Entry { int status; int unk4; Variant value; };
struct Data { int unk0; unsigned mask; Entry entries[1]; };
struct TableData { int unk0; unsigned mask; };
struct Table { TableData* data; unsigned FUN_00918C50(const unsigned*, unsigned); };
struct Context { int pad0[4]; Data* data; int unk14; int unk18; Table table; };
struct Iterator {
    Data** owner; unsigned index;
    __forceinline bool AtEnd() const {
        return owner == 0 || *owner == 0 || index > (*owner)->mask;
    }
};
__forceinline Iterator Begin(Data** p) {
    Iterator it;
    it.owner = p;
    if (!*p) { it.owner = 0; it.index = 0; }
    else {
        unsigned n = (*p)->mask;
        it.index = 0;
        Entry* e = (*p)->entries;
        do { if (e->status != -2) break; ++it.index; ++e; } while (it.index <= n);
    }
    return it;
}
// Traverses live entries and sets referenced values when their keys occur in the table.

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int v6(int a);
};
struct Base0 { virtual void b0(); int a, b, c; };
struct Holder : Base0, Inner {
};
struct GASSuperObject {
    char pad[0x20];
    Holder* held;
    int vfunction7(int a);
};

void* __stdcall GMemory_Alloc(unsigned int size);

class GASMovieClipObject {
public:
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    GASMovieClipObject(int arg);
};

inline void* operator new(unsigned int, void* p) throw() { return p; }

class GASMovieClipCtorFunction {
public:
    GASMovieClipObject* vfunction13(int arg);
};

struct GASValue { unsigned char type; unsigned char p1, p2, p3; int v1, v2, v3; GASValue* FUN_00983020(GASValue*, unsigned); void FUN_00983360(); };
struct State { int a, b, c; };
void __fastcall FUN_00980BF0(State*);
// The receiver class is unknown; use a thiscall function pointer for its ABI.
int FUN_0093A8F0();
typedef int (__thiscall *InvokeFunction)(void*, GASValue*, int, int);
struct Interface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual bool f6(void*, int, GASValue*); };
struct Object { int a, b, c, d; Interface iface; };
// Looks up a value and forwards callable values for processing.

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxMovieDataDef {
public:
    ~GFxMovieDataDef();
    GFxMovieDataDef* vfunction1(unsigned char flags);
};

// From src/ThirdParty_Scaleform/0x00938D10_FUN_00938D10.cpp
// FUNCTION: 0x00938D10
void __fastcall FUN_00938D10(Context* self) {
    Iterator it = Begin(&self->data);
    for (;;) {
        if (it.AtEnd()) { self->unk18 = 0; return; }
        Variant* e = &(*it.owner)->entries[it.index].value;
        if (e->type == 8 || e->type == 11) {
            unsigned key = e->value.key;
            TableData* t = self->table.data;
            if (t) {
                unsigned hash = 0x1505;
                unsigned j = 4;
                do {
                    hash *= 0x1003f;
                    --j;
                    hash += ((unsigned char*)&key)[j];
                } while (j > 0);
                int index = self->table.FUN_00918C50(&key, t->mask & hash);
                if (index >= 0) {
                    int* found = (int*)((char*)t + (index * 3 + 3) * 4);
                    if (found && found + 1) e->value.FUN_00980C30(1);
                }
            }
        }
        unsigned n = (*it.owner)->mask;
        if (it.index <= n && ++it.index <= n) {
            do { if ((*it.owner)->entries[it.index].status != -2) break; ++it.index; } while (it.index <= n);
        }
    }
}

// From src/ThirdParty_Scaleform/0x00939D00_FUN_00939D00.cpp
// FUNCTION: 0x00939D00
int GASSuperObject::vfunction7(int a)
{
    return held->v6(a);
}

// From src/ThirdParty_Scaleform/0x00939ED0_FUN_00939ED0.cpp
// FUNCTION: 0x00939ED0
GASMovieClipObject* GASMovieClipCtorFunction::vfunction13(int arg) {
    GASMovieClipObject* p = (GASMovieClipObject*)GMemory_Alloc(0x3c);
    if (p) {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASMovieClipObject(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0093ACF0_FUN_0093ACF0.cpp
// FUNCTION: 0x0093ACF0
int __fastcall FUN_0093ACF0(void* self, void*, Object* object, int a, int b, int c) {
    GASValue value;
    State state;
    value.type = 0;
    if (object->iface.f6(self, a, &value) && (value.type == 8 || value.type == 11)) {
        int result = ((InvokeFunction)FUN_0093A8F0)(self, value.FUN_00983020((GASValue*)&state, (unsigned)self), b, c);
        FUN_00980BF0(&state);
        if (value.type >= 5) value.FUN_00983360();
        return result;
    }
    if (value.type >= 5) value.FUN_00983360();
    return 0;
}

// From src/ThirdParty_Scaleform/0x0093BD70_FUN_0093BD70.cpp
// FUNCTION: 0x0093BD70
GFxMovieDataDef* GFxMovieDataDef::vfunction1(unsigned char flags)
{
    this->GFxMovieDataDef::~GFxMovieDataDef();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
