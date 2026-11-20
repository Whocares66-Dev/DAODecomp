struct GLock { void Lock(); void Unlock(); };
struct GEvent { void SetEvent(); };

struct Inner24 { int pad0; void FUN_0090F6E0(char*); };
struct Inner28 { void FUN_0090B410(int*); };
struct Owner {
    int pad0[4];
    GLock* lock;
    int state;
    int pad18;
    int value;
    int pad20;
    Inner24 inner24;
    GEvent event;
    void FUN_0090BCE0(char*);
};

// Updates the state and signals the associated event while holding the lock.
// FUNCTION: 0x0090BCE0
void Owner::FUN_0090BCE0(char* param_1) {
    GLock* lockAddress = (GLock*)((char*)this->lock + 0x14);
    lockAddress->Lock();
    this->state = 2;
    this->inner24.FUN_0090F6E0(param_1);
    ((Inner28*)((char*)this->lock + 0x28))->FUN_0090B410(&this->value);
    this->event.SetEvent();
    lockAddress->Unlock();
}
