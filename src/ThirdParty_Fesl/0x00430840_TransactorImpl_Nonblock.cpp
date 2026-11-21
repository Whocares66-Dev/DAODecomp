#include <intrin.h>
#include <string.h>

#pragma intrinsic(_ReadWriteBarrier)

struct FeslCallback {
    int unk0, unk4, unk8, unkC, unk10, unk14;
};

struct FeslObject {
    char pad0[0x1c];
    int unk1C, unk20, unk24, unk28;
};

struct FeslEntry {
    int identifier, unk4;
    FeslCallback callback;
    char pad20[0x1c];
    char payload[16];
    unsigned size, unk50, unk54;
    int unk58;
};

struct ErrorQueue {
    bool AddNewErrorCase(int code, FeslCallback callback, const void* payload,
                         volatile unsigned size);
};

struct Logger {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void __cdecl Log(int level, const char* format, ...);
};

extern Logger* DAT_00C1D9E8;
extern int DAT_00C1D9E4;

struct FeslService {
    virtual void vf00();
    virtual int vf04();
};

struct FeslTransport {
    virtual void vf00();
    virtual void vf04(FeslObject*, int identifier);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int vf14(int, FeslObject*);
    virtual int vf18(FeslObject*, int, int);
};

struct FeslFactory;
typedef int (__thiscall *FactoryMethod)(FeslFactory*, FeslObject*, int);

struct FeslFactoryMethods {
    void* unk0[9];
    FactoryMethod vf24;
};

FeslFactory* FUN_00425C00();

struct TransactorImpl {
    virtual ~TransactorImpl() throw();
    virtual void vf04(void*, void*, unsigned);
    virtual void vf08(void*, const void*, unsigned, int);
    virtual int vf0C(FeslObject*);
    virtual void vf10(void*, unsigned, unsigned, int);
    virtual int vf14(void*);
    virtual void vf18(const void*, const void*, unsigned);
    virtual void vf1C(const void*, unsigned, unsigned);
    virtual void vf20(unsigned);
    virtual void Nonblock(FeslObject*, const FeslCallback*, const void*, unsigned, int);

    FeslEntry* FUN_0042FC80();
    void FUN_004209F0(FeslEntry*, unsigned delay);
    int FUN_0042FB90(FeslObject*, const char*);

    char pad4[0x1c];
    int unk20;
    FeslObject* unk24;
    FeslTransport* unk28;
    char pad2C[0x3394];
    FeslService* unk33C0;
    char pad33C4[0x10];
    ErrorQueue errors;
};

// FUNCTION: 0x00430840
void TransactorImpl::Nonblock(FeslObject* obj, const FeslCallback* callback,
                              const void* payload, unsigned size, int delay) {
    if (!callback->unk0 && !callback->unk8) {
        vf0C(obj);
        return;
    }

    volatile unsigned length = size;
    if (size > 16) {
        length = 16;
        DAT_00C1D9E8->Log(0, "TransactorImpl::Nonblock exceeded max payload size, "
                            "payload truncated from %d down to %d bytes\n", size, 16);
    }
    if (obj->unk20) {
        errors.AddNewErrorCase(-0x67, *callback, payload, length);
        return;
    }

    int owner = obj->unk28;
    if (owner != unk33C0->vf04()) {
        errors.AddNewErrorCase(-0x69, *callback, payload, length);
    } else {
        FeslEntry* entry = FUN_0042FC80();
        FUN_004209F0(entry, delay);
        entry->callback = *callback;
        entry->size = length;
        memcpy(entry->payload, payload, entry->size);
        entry->unk4 = 1;

        unk28->vf04(obj, entry->identifier);
        obj->unk24 = entry->identifier;
        obj->unk1C = unk28->vf18(obj, 1, 0);

        FeslFactory* factory = FUN_00425C00();
        // Select the dispatch slot before the transport call supplies its argument.
        const FeslFactoryMethods* methods = *reinterpret_cast<FeslFactoryMethods**>(factory);
        const FactoryMethod& submit = methods->vf24;
        entry->unk58 = submit(factory, obj, unk28->vf14(DAT_00C1D9E4, obj));
        if (!entry->unk58) {
            if (FUN_0042FB90(obj, "->N"))
                errors.AddNewErrorCase(-0x6f, *callback, payload, length);
        } else {
            ++unk20;
            return;
        }
    }
    _ReadWriteBarrier();
}
