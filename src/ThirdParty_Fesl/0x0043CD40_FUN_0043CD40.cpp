// These unnamed types are identified by the same constructor vftables as
// the declarations in the matched function 0x0043F110. No RTTI name is known.
namespace {
extern const int PTR_FUN_00AE1C00;
extern const int PTR_FUN_00AE1BA4;
extern const int PTR_FUN_00AE570C;
extern const int PTR_FUN_00AE5738;
template<const int& Table> struct ReceiverForVtable;
}

struct List {
    int unk0, unk4, allocator;
    void FUN_0043A8C0() throw();
    __forceinline ~List() throw() { FUN_0043A8C0(); }
};

namespace {
template<> struct ReceiverForVtable<PTR_FUN_00AE1C00> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual int vf04() = 0;
    virtual void* vf08(const char*) = 0;
    virtual void* vf0C(int) = 0;
    virtual void vf10(void*) = 0;
};
template<> struct ReceiverForVtable<PTR_FUN_00AE1BA4> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual const char* vf04() const = 0;
    virtual int vf08() = 0;
    virtual void* vf0C() = 0;
    virtual bool vf10(char*, char*, unsigned int) = 0;
    virtual void vf14() = 0;
    virtual void vf18(int) = 0;
    virtual void vf1C() = 0;
};
template<> struct ReceiverForVtable<PTR_FUN_00AE570C> : ReceiverForVtable<PTR_FUN_00AE1C00> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual int vf04();
    virtual void* vf08(const char*);
    virtual void* vf0C(int);
    virtual void vf10(void*);
    List unk4;
};
template<> struct ReceiverForVtable<PTR_FUN_00AE5738> : ReceiverForVtable<PTR_FUN_00AE1BA4> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual const char* vf04() const;
    virtual int vf08();
    virtual void* vf0C();
    virtual bool vf10(char*, char*, unsigned int);
    virtual void vf14();
    virtual void vf18(int);
    virtual void vf1C();
    int unk4[8];
    ReceiverForVtable<PTR_FUN_00AE570C> unk24;
};
}

extern int (__cdecl *DAT_00BF1E04)(void*, void*);
// Compares two achievement groups through the configured comparator.
// FUNCTION: 0x0043CD40
bool FUN_0043CD40(ReceiverForVtable<PTR_FUN_00AE5738> a,
                  ReceiverForVtable<PTR_FUN_00AE5738> b) throw()
{
    return DAT_00BF1E04(&a, &b) < 0;
}

