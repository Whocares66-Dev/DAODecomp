#include <intrin.h>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#include <ctype.h>

extern "C" unsigned int __cdecl _towlower(int c);
extern int FUN_009869D0(int*, int, int*, const int*);
const int DAT_00C3FB70 = 0;

struct RefObj { int pad[3]; int refs; void FUN_009802B0() throw(); };
struct StrRef { RefObj* ref; ~StrRef() throw() { RefObj* p=ref; if (--p->refs == 0) p->FUN_009802B0(); } bool FUN_0092F920(const StrRef&) const throw(); bool FUN_0092F970(const StrRef&) const throw(); };
struct ResolvedValue;
struct GASValue {
 unsigned char type; unsigned char unk1,unk2,unk3; union { bool boolean; int unk4; }; union { struct { int unk8,unkC; }; double number; };
 GASValue() throw() { type=0; } GASValue(bool b) throw() { type=2; boolean=b; }
 
 ResolvedValue FUN_00983FA0(GASEnvironment*,int) const throw();
 StrRef* FUN_00983980(StrRef*,GASEnvironment*,int) const throw();
 double FUN_00983A20(GASEnvironment*) const throw(); void FUN_00983360() throw();
 bool FUN_00984420(GASEnvironment*,const GASValue*) const throw();
 GASValue FUN_00984930(GASEnvironment*,const GASValue*,int) const;
};
struct ResolvedValue : GASValue { ~ResolvedValue() throw() { if(type>=5) FUN_00983360(); } };
bool FUN_0092A970(double) throw(); bool FUN_0092FD70(double) throw(); bool FUN_0092FDA0(double) throw(); bool FUN_009B2A10(double) throw(); bool FUN_009B2AB0(double) throw();
__forceinline bool IsNaN(double x) { union { double d; __int64 q; } u; u.d=x; return (u.q&0x7ff0000000000000LL)==0x7ff0000000000000LL && (u.q&0xfffffffffffffLL)!=0; }
__forceinline bool NumericLess(double x,double y) {
 if(x==y) { _ReadWriteBarrier(); return false; }
 return ((FUN_009B2AB0(x)&&FUN_009B2A10(y)) || (FUN_009B2AB0(y)&&FUN_009B2A10(x)) || FUN_0092FD70(x)) ? false : FUN_0092FD70(y) ? true : FUN_0092FDA0(y) ? false : FUN_0092FDA0(x) ? true : x<y;
}

// Compares resolved values using string ordering or numeric ordering.

struct UnknownRange {
 int start, length, unk8;
 int FUN_0091FB10(int) const;
};

// Finds the insertion position for a value among ranges.

struct FUN_00986B30 {
    volatile int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20;
    FUN_00986B30(int param_1, int param_2);
};

struct RCPtr { int* p; void Assign(const RCPtr& other); };

struct ObjNode;
struct ObjOps {
    void (__fastcall *addRef)(ObjNode* n);
    void (__fastcall *release)(ObjNode* n, int flag);
};
struct ObjNode { int unk0; int unk4; ObjOps* ops; };

struct Rec {
    ObjNode* node;
    RCPtr a;
    RCPtr b;
    int c, d, e, f, g;
    char h;
    Rec* Assign(const Rec& o);
};

// Assignment operator: copies a node handle (add-ref'd via its ops table) plus two ref-counted pointers and plain fields.

void FUN_009866A0();
struct FUN_00986CD0 { unsigned short* current; unsigned short* next; unsigned short* end; unsigned value; bool special; void Update(); };

// Scaleform-style cursor: resets the current pointer from buf, and if the byte there is '&' calls the member at 0x00986310.
class StreamCursor {
public:
    char* cur;      // +0x00
    char* buf;      // +0x04
    char* end;      // +0x08
    void* result;   // +0x0C
    bool flag;      // +0x10
    void FUN_00986310();
    void Advance();
};

// Object at +0x04 of the cursor; its method at 0x0090E7B0 takes one stack argument.
class StreamSub {
public:
    void* FUN_0090E7B0(void* arg);
};

struct Object;
struct Ops { void (__thiscall *addref)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; Ops* unk8; };
struct Key { Object* p; unsigned FUN_009A0530(Object*); };
struct Table { int unk0; unsigned unk4; };
struct Container { Table* unk0; int FUN_00986D90(Key*, unsigned); int FUN_00986D30(Key*); };
// Looks up a key using its object's hash and the table mask.

struct IndexRange;
struct IndexResult { IndexRange* owner; unsigned index; };
struct IndexRange {
    int unk00; unsigned unk04;
    int FUN_00986170(int value);
    IndexResult FUN_00986DF0(int value);
};
// Returns a bounded index in this range.

int FUN_00986A70(int* a, int b, int* c, unsigned int d);
struct Pair { int first; int second; };
// Searches records using a local pair of input values.

int __cdecl _iswspace(unsigned int);
unsigned int __stdcall FUN_0090E7B0(char**);
struct ParserState {
    char* current;
    char* next;
    char* end;
    unsigned int character;
    char entities;
    void FUN_00986310();
};
struct Parser {
    int unk0;
    ParserState state;
    void FUN_00986F40();
};
// Skips whitespace while advancing the parser state.

// From src/ThirdParty_Scaleform/0x00984930_FUN_00984930.cpp
// FUNCTION: 0x00984930
GASValue GASValue::FUN_00984930(GASEnvironment* env,const GASValue* other,int dir) const {
 if(!dir) return GASValue(FUN_00984420(env,other));
 ResolvedValue a=FUN_00983FA0(env,0), b=other->FUN_00983FA0(env,0);
 if(a.type==5 && b.type==5) {
  if(dir<0) { StrRef y,x; return GASValue(a.FUN_00983980(&x,env,-1)->FUN_0092F920(*b.FUN_00983980(&y,env,-1))); }
  else { StrRef y,x; return GASValue(a.FUN_00983980(&x,env,-1)->FUN_0092F970(*b.FUN_00983980(&y,env,-1))); }
 }
 if(const_cast<const unsigned char&>(reinterpret_cast<const volatile unsigned char&>(env->unk7c))>6 && (!a.type || !b.type)) return GASValue();
 double x,y;
 if(dir<0) { x=a.FUN_00983A20(env); y=b.FUN_00983A20(env); }
 else { y=a.FUN_00983A20(env); x=b.FUN_00983A20(env); }
 if(IsNaN(x)||FUN_0092A970(y)) return GASValue();
 return GASValue(NumericLess(x,y));
}

// From src/ThirdParty_Scaleform/0x00986170_FUN_00986170.cpp
// FUNCTION: 0x00986170
unsigned __fastcall FUN_00986170(void* self, void*, int value) {
 if (!((unsigned*)self)[1]) return 0;
 unsigned lo = 0, hi = ((unsigned*)self)[1] - 1, previous = 0;
 while (lo < hi) {
  if (hi == (unsigned)-1) break;
  unsigned mid = (lo + hi) >> 1;
  UnknownRange* r = &(*(UnknownRange**)self)[mid];
  int cmp;
  if (value >= r->start && value <= r->start + r->length - 1) return mid;
  if (value < r->start) cmp = r->start - value;
  else cmp = r->length - value + r->start;
  if (cmp == 0) return mid;
  if (cmp < 0) { previous = lo; lo = mid + 1; }
  else hi = mid - 1;
 }
 if (lo == hi && (*(UnknownRange**)self)[lo].FUN_0091FB10(value) == 0) return lo;
 while (previous < hi) {
  UnknownRange* r = &(*(UnknownRange**)self)[previous + 1];
  int cmp;
  if (value >= r->start && value <= r->start + r->length - 1) return previous;
  if (value < r->start) cmp = r->start - value;
  else cmp = r->length - value + r->start;
  if (cmp >= 0) break;
  ++previous;
 }
 return previous;
}

// From src/ThirdParty_Scaleform/0x00986280_FUN_00986280.cpp
// FUNCTION: 0x00986280
bool FUN_00986280(unsigned int* out, const char* s, unsigned int n)
{
    if (n == 0) return false;
    const char* p = s;
    unsigned int v = 0;
    for (unsigned int i = 0; i < n; i++, p++) {
        if (!isxdigit(*p)) return false;
        v <<= 4;
        int ch = *p;
        signed char c = (signed char)_towlower(ch);
        unsigned char lo = (unsigned char)c;
        if ((unsigned char)(lo - '0') <= 9) v |= c & 0xf;
        else if ((unsigned char)(lo - 'a') <= 5) v |= ((c - 1) & 0xf) + 10;
    }
    *out = v;
    return true;
}

// From src/ThirdParty_Scaleform/0x00986B30_FUN_00986B30.cpp
// FUNCTION: 0x00986B30
FUN_00986B30::FUN_00986B30(int param_1, int param_2) {
    unk00 = 0;
    unk04 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = param_1;
    unk14 = param_1;
    unk18 = 0;
    unk1C = param_2;
    unk20 = 0;
}

// From src/ThirdParty_Scaleform/0x00986C60_FUN_00986C60.cpp
// FUNCTION: 0x00986C60
Rec* Rec::Assign(const Rec& o)
{
    if (o.node) o.node->ops->addRef(o.node);
    if (node) node->ops->release(node, 0);
    node = o.node;
    a.Assign(o.a);
    b.Assign(o.b);
    c = o.c;
    d = o.d;
    e = o.e;
    f = o.f;
    g = o.g;
    h = o.h;
    return this;
}

// From src/ThirdParty_Scaleform/0x00986CD0_FUN_00986CD0.cpp
// FUNCTION: 0x00986CD0
void FUN_00986CD0::Update() { unsigned short* p = next; *(unsigned short**)this = p; if (special && *p == 0x26) { ::FUN_009866A0(); return; } if (p < end) { value = *p; next = p + 1; } }

// From src/ThirdParty_Scaleform/0x00986D00_FUN_00986D00.cpp
// FUNCTION: 0x00986D00
void StreamCursor::Advance() {
    cur = buf;
    if (flag && *cur == '&') {
        FUN_00986310();
        return;
    }
    if (cur < end) {
        result = reinterpret_cast<StreamSub*>(&buf)->FUN_0090E7B0(&buf);
    }
}

// From src/ThirdParty_Scaleform/0x00986D30_FUN_00986D30.cpp
// FUNCTION: 0x00986D30
int Container::FUN_00986D30(Key* key) {
    if (!unk0) return -1;
    Key hashFunctor;
    Object* p = key->p;
    if (p) p->unk8->addref(p);
    unsigned hash = hashFunctor.FUN_009A0530(p);
    unsigned index = unk0->unk4 & hash;
    if (p) p->unk8->release(p, 0);
    return FUN_00986D90(key, index);
}

// From src/ThirdParty_Scaleform/0x00986DF0_FUN_00986DF0.cpp
// FUNCTION: 0x00986DF0
IndexResult IndexRange::FUN_00986DF0(int value) {
    int index = FUN_00986170(value);
    IndexResult result;
    result.owner = this;
    result.index = 0;
    if (index < 0) result.index = 0;
    else if ((unsigned)index >= unk04) result.index = unk04 - 1;
    else result.index = index;
    return result;
}

// From src/ThirdParty_Scaleform/0x00986E30_FUN_00986E30.cpp
// FUNCTION: 0x00986E30
int FUN_00986E30(int a, int b, int index, int key)
{
    int pair[2];
    pair[0] = a;
    pair[1] = b;
    int result = FUN_009869D0(&index, key, pair, &DAT_00C3FB70);
    if (result != -1)
        return index + result * 12;
    return 0;
}

// From src/ThirdParty_Scaleform/0x00986E80_FUN_00986E80.cpp
// FUNCTION: 0x00986E80
int FUN_00986E80(int first, int second, int records, int fourth)
{
    Pair local = { first, second };
    int index = FUN_00986A70(&records, fourth, &local.first, 0x00C3FB71);
    if (index != -1)
        return (int)((char*)records + index * 12);
    return 0;
}

// From src/ThirdParty_Scaleform/0x00986F40_FUN_00986F40.cpp
// FUNCTION: 0x00986F40
void Parser::FUN_00986F40() {
    ParserState* s = &state;
    while (s->current < s->end) {
        unsigned int c = state.character; if (!_iswspace(c)) return;
        s->current = s->next;
        if (s->entities && *s->next == '&') s->FUN_00986310();
        else if (s->next < s->end) s->character = FUN_0090E7B0(&s->next);
    }
}
