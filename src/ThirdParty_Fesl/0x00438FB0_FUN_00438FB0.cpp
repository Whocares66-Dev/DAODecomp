struct FeslContext { void FUN_0042E390(int); };
struct Service { virtual FeslContext* Get(); };
struct Manager { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual Service* Get(); };
extern Manager* DAT_00C1D9E4;
class List { public: int data[3]; ~List() throw(); };
namespace Fesl { class FeslDate { public: virtual ~FeslDate() throw() {} int data[2]; }; }
struct BaseA { virtual ~BaseA() throw() {} int pad[21]; };
struct BaseB { virtual ~BaseB() throw() {} };
struct BaseC : BaseB { List list; virtual ~BaseC() throw() {} };
struct Derived : BaseA { Fesl::FeslDate date; BaseC member; virtual ~Derived() throw(); };
// Unregisters the object and destroys its embedded list and date.
// FUNCTION: 0x00438FB0
Derived::~Derived() throw() {
    Service* s = DAT_00C1D9E4->Get();
    if (s && s->Get()) {
        Service* s2 = DAT_00C1D9E4->Get();
        FeslContext* c = s2 ? s2->Get() : 0;
        c->FUN_0042E390((int)this);
    }
}

