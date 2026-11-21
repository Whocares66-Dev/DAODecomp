#include <string.h>

struct FeslObject;
class ServiceHubImpl;
FeslObject* FUN_00423620() throw();

struct Item { int unk0[23]; };
void __fastcall FUN_0042F740(Item** first) throw();

struct FeslArray {
    Item* first;
    Item* last;
    Item* end;
    int unkC;
    Item* unk10;
    Item data[128];

    __forceinline FeslArray() throw() {
        unk10 = data;
        last = data;
        first = data;
        end = first + 128;
    }

    void FUN_0042ED70(unsigned count) throw();
};

struct FUN_0042A0F0 {
    int unk0[191];
    FUN_0042A0F0() throw();
};
// TransactorImpl::Nonblock passes this member to ErrorQueue::AddNewErrorCase.
typedef FUN_0042A0F0 ErrorQueue;

struct TitleParameters {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual int GetDefaultMaxSimultaneousTransactionCount() throw();
};

struct Provider {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual TitleParameters* vf14() throw();
};
extern Provider* DAT_00C1DA08;

// The destructor at 0x0042EFF0 restores these three interface tables.
extern const int PTR_FUN_00AE1B54, PTR_FUN_00AE1C00, PTR_FUN_00AE1A8C;
template<const int& Table> struct Interface;

template<> struct __declspec(novtable) Interface<PTR_FUN_00AE1B54> {
    __forceinline Interface() throw() {}
    virtual ~Interface() throw() {}
    virtual void vf04(void*, void*, unsigned) = 0;
    virtual void vf08(void*, const void*, unsigned, int) = 0;
    virtual int vf0C(void*) = 0;
    virtual void vf10(void*, unsigned, unsigned, int) = 0;
    virtual int vf14(void*) = 0;
    virtual void vf18(const void*, const void*, unsigned) = 0;
    virtual void vf1C(const void*, unsigned, unsigned) = 0;
    virtual void vf20(unsigned) = 0;
};

template<> struct Interface<PTR_FUN_00AE1C00> {
    __forceinline Interface() throw() {}
    virtual ~Interface() throw() {}
    virtual void vf04Connected() = 0;
    virtual void vf08Disconnected() = 0;
    virtual void connectionError(int) = 0;
    virtual void received(void*) = 0;
};

template<> struct Interface<PTR_FUN_00AE1A8C> {
    __forceinline Interface() throw() {}
    virtual ~Interface() throw() {}
    virtual void idle(unsigned) = 0;
};

extern const char DAT_00ADFF52;

struct Payload {
    int unk0;
    unsigned char bytes[16];
};

struct Record {
    bool used;
    const char* text;
    int unk8, unkC;
    struct Part {
        int unk0;
        Payload payload;

        __forceinline void clear() {
            memset(&payload, 0, sizeof(payload));
            unk0 = 0;
            payload.unk0 = 0;
            memset(payload.bytes, 0, sizeof(payload.bytes));
        }
    } part;
    int unk28;

    __forceinline Record() throw() {
        used = false;
        text = &DAT_00ADFF52;
        unk8 = 0;
        unkC = 0;
        unk28 = 0;
        part.clear();
    }
};

struct TransactorImpl : Interface<PTR_FUN_00AE1B54>, Interface<PTR_FUN_00AE1C00>,
                        Interface<PTR_FUN_00AE1A8C> {
    virtual ~TransactorImpl() throw();
    virtual void vf04(void*, void*, unsigned);
    virtual void vf08(void*, const void*, unsigned, int);
    virtual int vf0C(void*);
    virtual void vf10(void*, unsigned, unsigned, int);
    virtual int vf14(void*);
    virtual void vf18(const void*, const void*, unsigned);
    virtual void vf1C(const void*, unsigned, unsigned);
    virtual void vf20(unsigned);
    virtual void Nonblock(void*, const void*, const void*, unsigned, int);
    virtual void vf04Connected();
    virtual void vf08Disconnected();
    virtual void connectionError(int);
    virtual void received(void*);
    virtual void idle(unsigned);

    unsigned lastIdentifier;
    int unk10, recordCount, unk18, unk1C, unk20;
    void* unk24;
    void* unk28;
    FeslArray array;
    Record records[32];
    FeslObject* object;
    int unk33C4, unk33C8, unk33CC;
    ServiceHubImpl* owner;
    ErrorQueue errors;

    TransactorImpl(ServiceHubImpl*);
    __forceinline void initialize(ServiceHubImpl*) throw();
};

// Initializes the transactor's 32 record slots and fills its transaction array to the configured count.
// FUNCTION: 0x0042FA30
TransactorImpl::TransactorImpl(ServiceHubImpl* hub)
    : unk33C4(0), unk33C8(0), unk33CC(0) {
    initialize(hub);
}

__forceinline void TransactorImpl::initialize(ServiceHubImpl* hub) throw() {
    owner = hub;
    lastIdentifier = 0;
    unk10 = 0;
    recordCount = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;

    TitleParameters* parameters = DAT_00C1DA08->vf14();
    unsigned count = parameters->GetDefaultMaxSimultaneousTransactionCount();
    array.FUN_0042ED70(count);
    if (count > 0) {
        do {
            FUN_0042F740(&array.first);
            --count;
        } while (count);
    }

    object = FUN_00423620();
    unk18 = 0;
}
