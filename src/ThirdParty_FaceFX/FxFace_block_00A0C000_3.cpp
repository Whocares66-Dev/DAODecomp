
typedef void (__thiscall *IO)(void*, void*, int);

namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
struct Element { float a,b,c,d,e,f,g,h,i; int k,l; bool m; };
struct Storage { Element* volatile data; volatile unsigned capacity, size; void FUN_00A0BE50(unsigned); void FUN_00A0BED0(const Element&); };
typedef struct { char pad[0x44]; unsigned count; void FUN_00A0ABB0(int); void FUN_00A0AC30(int); } Target;
static struct {
 char pad[8]; Target* target; char padC[0x2c]; Storage storage;
 // Replaces the target and rebuilds the element array.

// From src/ThirdParty_FaceFX/0x00A0C5E0_FUN_00A0C5E0.cpp
// FUNCTION: 0x00A0C5E0
 void FUN_00A0C5E0(Target* p) {
  bool same = false;
  if (target) {
   if (p && target == p) same = true;
  }
  if (target) {
    if (!same) target->FUN_00A0AC30((int)this);
    Element* old = storage.data; storage.data = 0;
    unsigned cap = storage.capacity; storage.capacity = 0; storage.size = 0;
    OC3Ent::Face::FxFree(old, cap * 48);
    target = 0;
   }
  target = p;
  if (p) {
   if (!same) p->FUN_00A0ABB0((int)this);
   unsigned count = target->count;
   storage.FUN_00A0BE50(count);
   for (; count > 0; --count) {
    Element e;
    e.a=0.0; e.b=0.0; e.c=0.0; e.k=3; e.d=0.0; e.l=6; e.e=0.0; e.m=false; e.f=0.0; e.g=0.0; e.h=-2147483648.0f; e.i=0.0;
    storage.FUN_00A0BED0(e);
   }
  }
 }
} instance;
void use(Target* p) { instance.FUN_00A0C5E0(p); }

// From src/ThirdParty_FaceFX/0x00A0DF50_FUN_00A0DF50.cpp
// FUNCTION: 0x00A0DF50
unsigned* __cdecl FUN_00A0DF50(unsigned* p, unsigned short* value)
{
    unsigned* result = p;
    if (!*((char*)result + 12)) return result;
    bool writing = result[1] == 4 || result[1] == 2 || result[1] == 3;
    if (writing) {
        if (1 == result[2]) {
            unsigned temp = *value;
            unsigned i = 0, j = 1;
            do {
                ((char*)&temp)[i] ^= ((char*)&temp)[j];
                ((char*)&temp)[j] ^= ((char*)&temp)[i];
                ((char*)&temp)[i] ^= ((char*)&temp)[j];
                ++i; --j;
            } while (i < j);
            (*(IO**)(void*)result[0])[5]((void*)result[0], &temp, 2);
            return result;
        }
        (*(IO**)(void*)result[0])[5]((void*)result[0], value, 2);
        return result;
    }
    (*(IO**)(void*)result[0])[4]((void*)result[0], value, 2);
    if (1 == result[2]) {
        unsigned i = 0, j = 1;
        do {
            ((char*)value)[i] ^= ((char*)value)[j];
            ((char*)value)[j] ^= ((char*)value)[i];
            ((char*)value)[i] ^= ((char*)value)[j];
            ++i; --j;
        } while (i < j);
    }
    return result;
}

// From src/ThirdParty_FaceFX/0x00A0E1C0_FUN_00A0E1C0.cpp
// FUNCTION: 0x00A0E1C0
int __fastcall FUN_00A0E1C0(int param_1)
{
    int count = 0;
    int* p = (int*)(param_1 + 0x24);
    for (int i = 0x20; i != 0; --i) {
        if (p[-3] != 0) ++count;
        if (p[0] != 0) ++count;
        if (p[3] != 0) ++count;
        if (p[6] != 0) ++count;
        p += 12;
    }
    return count;
}
