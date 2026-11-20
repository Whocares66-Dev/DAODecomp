#include <intrin.h>
namespace OC3Ent { namespace Face {
void* FxAlloc(unsigned);
void FxFree(void*, unsigned);
class FxName { public: struct Entry; Entry** name; ~FxName(); };
}}
class Stub { public: unsigned GetDword_0x10(); };
struct OC3Ent::Face::FxName::Entry {
    virtual Stub* GetClass();
    virtual void unused();
    virtual void Destroy(int);
    int refs; char* text; unsigned capacity; unsigned length;
};
class FUN_00A08C30_this { public: void Remove(int*); };
class FxTable { public: bool FUN_00A09390(const char*); };
extern FUN_00A08C30_this* DAT_00C3FD28;
extern FxTable DAT_00C3FD30;
// FUNCTION: 0x00A09A90
OC3Ent::Face::FxName::~FxName() {
    if (DAT_00C3FD28 && name) {
        Entry* p = *name;
        Entry* volatile key = p;
        if (p && p->refs == 1) {
            if (!p->text) {
                char* s = (char*)FxAlloc(16); char* old = p->text; p->text = s; unsigned size = p->capacity; p->capacity = 16; *(volatile unsigned*)&p->length = 0; FxFree(old, size);
            }
            p->text[p->length] = 0;
            DAT_00C3FD30.FUN_00A09390(p->text);

            DAT_00C3FD28->Remove((int*)&key);
            name = 0;
        }
        if (--p->refs == 0) {
            unsigned size = p->GetClass()->GetDword_0x10();
            p->Destroy(0);
            FxFree(p, size);
        }
    }
}


