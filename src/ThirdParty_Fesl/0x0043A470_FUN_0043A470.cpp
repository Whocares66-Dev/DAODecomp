struct Entry { int data[34]; };
struct Result { char pad[0x40]; Entry* first; Entry* last; };
struct Service { Result* FUN_00439C00(void*); };
struct Manager {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual Service* f3c();
};
extern Manager* DAT_00C1D9E4;
struct Object { int pad0; char unk04[0x74]; int unk78; };
// Selects an entry when the index is within the retrieved range.
// FUNCTION: 0x0043A470
void __fastcall FUN_0043A470(Object* self, void*, int index) {
    Service* service = DAT_00C1D9E4->f3c();
    Result* result = service->FUN_00439C00(self->unk04);
    if (index >= 0 && index < result->last - result->first)
        self->unk78 = index;
}

