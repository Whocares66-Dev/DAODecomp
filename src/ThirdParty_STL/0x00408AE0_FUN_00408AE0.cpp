typedef struct {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(void*);
    void* FUN_00408AE0(void* p);
} Object;
// Calls the fifth virtual function and returns its argument.
// FUNCTION: 0x00408AE0
void* Object::FUN_00408AE0(void* p) { volatile int unused = 0; f4(p); return p; }
