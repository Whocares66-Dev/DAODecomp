#include <string.h>
// Constructor of a Fesl object holding an EASTL list; registers itself with the Fesl context.
struct FeslContext {
    void FUN_0042E390(int object);
};
struct Inner {
    virtual FeslContext* GetContext();
};
struct Outer {
    virtual Inner* GetInner();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual Inner* Get();
};
namespace Physics {
class MemoryReadStream {
public:
    void vfunction8(const void* p);
};
}
extern Outer* DAT_00C1D9E4;

struct ListNode {
    ListNode* next;
    ListNode* prev;
    Physics::MemoryReadStream s;
    __forceinline ListNode() {
        memset(this, 0, 8);
        s.vfunction8("EASTL list");
        next = this;
        prev = this;
    }
};

struct Base1 { virtual void a(); };
struct Base2 { virtual void b(); };

struct FUN_0043CDA0_Obj : Base1 {
    bool unk4;
    char pad5[0x1f];
    Base2 second;
    ListNode list;
    FUN_0043CDA0_Obj();
};

static __forceinline FeslContext* Ctx()
{
    Inner* q = DAT_00C1D9E4->Get();
    return q ? q->GetContext() : 0;
}

// FUNCTION: 0x0043CDA0
FUN_0043CDA0_Obj::FUN_0043CDA0_Obj()
{
    if (Ctx()) {
        Ctx()->FUN_0042E390((int)this);
    }
    unk4 = false;
}
