class ServiceHubImpl;
struct FeslEntry;
class TagFieldOwner;
extern const char* DAT_00BF111C;
extern const char* DAT_00BF175C;
extern const char* DAT_00BF1760;
extern unsigned DAT_00BF1764;
extern const char* DAT_00BF1768;
extern const char* DAT_00BF176C;
extern unsigned DAT_00BF1770;
extern unsigned char DAT_00C1D9F0;

// Layout names reused from the matched sibling handler at 0x00427400.
// Neither interface has RTTI; these labels do not propose original names.
struct __declspec(novtable) FeslTransactionInterface {
    virtual void* vf00() = 0;
    virtual FeslEntry* vf04(TagFieldOwner*) = 0;
    virtual ~FeslTransactionInterface() throw();
};
struct FeslServiceInterface {
    virtual void* vf00() = 0;
    virtual FeslEntry* vf04(TagFieldOwner*) = 0;
    virtual ~FeslServiceInterface() throw();
    virtual ServiceHubImpl* GetHub() { return hub; }
    ServiceHubImpl* hub;
    __forceinline FeslServiceInterface(ServiceHubImpl* owner) throw() : hub(owner) {}
};
struct FeslObject : FeslTransactionInterface, FeslServiceInterface {
    virtual void* vf00();
    virtual FeslEntry* vf04(TagFieldOwner*);
    virtual ~FeslObject() throw();
    virtual void vf0C(void*);
    virtual void vf10(void*);
    FeslObject(ServiceHubImpl* owner) throw();
};

// Constructs the chunk transaction handler and initializes its two descriptors.
// FUNCTION: 0x00426DE0
FeslObject::FeslObject(ServiceHubImpl* owner) throw() : FeslServiceInterface(owner)
{
    if (DAT_00C1D9F0 == 0) {
        DAT_00BF175C = DAT_00BF111C;
        DAT_00BF1760 = "GetNextChunk";
        DAT_00BF1764 = 0;
        DAT_00BF1768 = DAT_00BF111C;
        DAT_00BF176C = "ExpireAllChunks";
        DAT_00BF1770 = 0;
        DAT_00C1D9F0 = 1;
    }
}
