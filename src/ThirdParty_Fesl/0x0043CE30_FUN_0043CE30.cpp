struct FeslList_0043A8C0 {
    int unk0, unk4, allocator;
    void FUN_0043A8C0() throw();
    __forceinline ~FeslList_0043A8C0() throw() { FUN_0043A8C0(); }
};

class FeslBase_00AE1C00 {
public:
    virtual ~FeslBase_00AE1C00() throw() {}
    virtual int vf04() = 0;
    virtual void* vf08(const char*) = 0;
    virtual void* vf0C(int) = 0;
    virtual void vf10(void*) = 0;
};

class FeslBase_00AE1BA4 {
public:
    virtual ~FeslBase_00AE1BA4() throw() {}
    virtual const char* vf04() const = 0;
    virtual int vf08() = 0;
    virtual void* vf0C() = 0;
    virtual bool vf10(char*, char*, unsigned int) = 0;
    virtual void vf14() = 0;
    virtual void vf18(int) = 0;
    virtual void vf1C() = 0;
};

class FeslSub_00AE570C : public FeslBase_00AE1C00 {
public:
    virtual ~FeslSub_00AE570C() throw() {}
    virtual int vf04();
    virtual void* vf08(const char*);
    virtual void* vf0C(int);
    virtual void vf10(void*);
    FeslList_0043A8C0 unk4;
};

// Scalar deleting destructor of a Fesl class (vftable 0x00AE5738) owning a sub-object at +0x24 with a list at +0x28.
class FeslUnknown_0043CE30 : public FeslBase_00AE1BA4 {
public:
    FeslUnknown_0043CE30();
    virtual ~FeslUnknown_0043CE30() throw() {}
    virtual const char* vf04() const;
    virtual int vf08();
    virtual void* vf0C();
    virtual bool vf10(char*, char*, unsigned int);
    virtual void vf14();
    virtual void vf18(int);
    virtual void vf1C();
    virtual void vf20();
    int unk4[8];
    FeslSub_00AE570C unk24;
};

FeslUnknown_0043CE30::FeslUnknown_0043CE30() {}

// FUNCTION: 0x0043CE30 FeslUnknown_0043CE30::`scalar deleting destructor'
