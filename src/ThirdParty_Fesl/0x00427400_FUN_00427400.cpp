#include <stdio.h>
#include <stdlib.h>

class ServiceHubImpl;
namespace Fesl {
struct Allocator {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void* Alloc(size_t size, unsigned flags);
};
}
extern Fesl::Allocator* DAT_00C1D9E0;

// Local layout names for the RTTI-less interfaces. The primary table at
// 0x00AE3A20 includes the builders for the "fsys" system transactions.
struct __declspec(novtable) FeslTransactionInterface {
    virtual void* vf00() = 0;
    virtual void* vf04(void*) = 0;
    virtual ~FeslTransactionInterface() throw();
    virtual void vf0C() = 0;
    virtual void vf10(void*, const char*, const char*, const char*, const char*, const char*, const char*, const char*) = 0;
    virtual void vf14(void*, int, const char*) = 0;
    virtual void vf18(void*) = 0;
    virtual void vf1C(void*) = 0;
    virtual void vf20(void*) = 0;
};

// At +4 the constructor installs 0x00AE282C, then 0x00AE3A10.
// The last slot returns the ServiceHubImpl pointer.
struct FeslServiceInterface {
    virtual void* vf00() = 0;
    virtual void* vf04(void*) = 0;
    virtual ~FeslServiceInterface() throw();
    virtual ServiceHubImpl* GetHub() { return hub; }

    ServiceHubImpl* hub;
    __forceinline FeslServiceInterface(ServiceHubImpl* owner) throw() : hub(owner) {}
};

// At +0x0C the constructor installs 0x00AE1A8C, then 0x00AE3A08.
// Its callback at 0x0042E9D0 reads the state and returns with ret 0x0C.
struct FeslStateListener {
    virtual ~FeslStateListener() throw();
    virtual void OnState(int state, unsigned, unsigned) = 0;
};

struct FeslObject : FeslTransactionInterface, FeslServiceInterface, FeslStateListener {
    virtual void* vf00();
    virtual void* vf04(void*);
    virtual ~FeslObject() throw();
    virtual void vf0C();
    virtual void vf10(void*, const char*, const char*, const char*, const char*, const char*, const char*, const char*);
    virtual void vf14(void*, int, const char*);
    virtual void vf18(void*);
    virtual void vf1C(void*);
    virtual void vf20(void*);
    virtual void OnState(int state, unsigned, unsigned);

    // Its only caller passes this in ECX. The method initializes a shared
    // message table, so its own body has no need to read this.
    void FUN_00422740() throw();

    bool unk10;
    bool unk11;

    __forceinline FeslObject(ServiceHubImpl* owner) throw() : FeslServiceInterface(owner) {
        unk11 = false;
        unk10 = false;
        FUN_00422740();
    }

    static __forceinline void* operator new(size_t size) throw() {
        if (!DAT_00C1D9E0) {
            printf("no FESL allocator defined\n");
        }
        return DAT_00C1D9E0 ? DAT_00C1D9E0->Alloc(size, 0) : malloc(size);
    }
};

// Constructs the hub's handler for FESL system transactions and initializes its message names.
// FUNCTION: 0x00427400
FeslObject* FUN_00427400(ServiceHubImpl* owner) {
    return new FeslObject(owner);
}
