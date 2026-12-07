#pragma once
// The FESL service hub (no RTTI; "ServiceHubImpl::Idle" log string in 0x0042D310). Singleton pointer at 0x00C1D9E4;
// factory 0x00430B10 allocates 0x764 bytes and calls constructor 0x0042FE80; non-deleting destructor 0x0042F830 logs
// uncleaned entries of services[19] and managers[9]; vftable 0x00AE4968 has 32 slots, slot 0 = scalar deleting
// destructor 0x0042FFB0.
#include <stddef.h>
#include <EASTL/fixed_map.h>
#include <EASTL/fixed_vector.h>
#include "Fesl/ServiceHub.h"
#include "Fesl/FeslUnknown_0041CD10.h"
#include "Fesl/ContainerAllocator.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/TitleParametersImpl.h"
namespace Fesl { struct DomainPartition; }
namespace Fesl { class TxnService; }

class TransactorImpl;
namespace Fesl
{
class AriesConnection;
class SystemService;
class HostResolverImpl;
} // namespace Fesl

class ServiceHubImpl : public Fesl::ServiceHub
{
  public:
    ServiceHubImpl(); // 0x0042FE80

    void RemoveListener(Fesl::IdleListener *listener); // 0x0041E300
    void ShutdownTransport();                          // 0x0041E330
    static __forceinline void operator delete(void *p)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }

    void FUN_00428900();   // 0x00428900, runs and clears the deferred calls at +0x104
    void DisconnectFesl(); // 0x0041E430: tells the FESL connection's listeners it closed (-205) and closes it
    void ConnectFesl();    // 0x00428940: reads the MAC address and looks up the FESL server (or the given host)
    void Idle();           // 0x0042D310
    void AddIdleListener(Fesl::IdleListener *listener); // 0x0041E2D0, out-of-line AddListener
    void InitializeTransport(); // 0x00430000: creates the lookup manager, the FESL connection and its transactor
    void FUN_00430100();        // 0x00430100: creates the theater connection, its transactor and services[18]
    void StartTheaterLookup();  // 0x00430210: starts the theater lookup
    void FUN_0041E3B0(int status, void *context); // 0x0041E3B0: the lookup completion callback
    void FUN_00423460(short port, int ip);        // 0x00423460: the FESL lookup completion callback

    // Registers listener in the first free slot (inlined by its callers, e.g. 0x004281D0).
    __forceinline void AddListener(Fesl::IdleListener *listener)
    {
        int i = 0;
        Fesl::IdleListener **slot = listeners;
        for (; i < 16; ++i, ++slot)
        {
            if (!*slot)
            {
                listeners[i] = listener;
                break;
            }
        }
    }

    virtual ~ServiceHubImpl() throw();                       // slot 0: body 0x0042F830, scalar deleting 0x0042FFB0
    virtual void *GetService0();                             // slot 1, 0x0042F930
    virtual void *GetService8();                             // slot 2, 0x00866CA0
    virtual void *GetService5();                             // slot 3 (folded getter of +0x80)
    virtual Fesl::TxnService *GetService10();                            // slot 4, 0x0086E100
    virtual void *GetService11();                            // slot 5, 0x0042F980
    virtual void *GetService4();                             // slot 6, 0x0042F950
    virtual void *GetService16();                            // slot 7, 0x00844F90
    virtual void *GetService17();                            // slot 8, 0x0042F9B0
    virtual void *GetService9();                             // slot 9, 0x0042F970
    virtual void *GetService18();                            // slot 10 (folded getter of +0xB4)
    virtual void *GetService7();                             // slot 11, 0x0042F960
    virtual void *GetManager3();                             // slot 12, 0x0042F9E0
    virtual void *GetManager4();                             // slot 13, 0x0042F9F0
    virtual void *GetManager6();                             // slot 14, 0x0042FA20
    virtual void *GetManager0();                             // slot 15, 0x0042F9C0
    virtual void *GetManager7();                             // slot 16 (folded getter of +0xD4)
    virtual void *GetManager1();                             // slot 17, 0x0042F9D0
    virtual void *GetManager5();                             // slot 18, 0x0042FA00
    virtual void *GetManager8();                             // slot 19, 0x0042FA10
    virtual void *GetManager2();                             // slot 20, 0x0086E0F0
    virtual Fesl::DomainPartition * vf54();                             // slot 21, 0x0041E2B0
    virtual Fesl::TitleParametersImpl *GetTitleParameters(); // slot 22, 0x0042F920
    virtual void RemoveRegistrations(int value);             // slot 23, 0x00430B70
    virtual void *GetService1();                             // slot 24 (folded getter of +0x70)
    virtual void *GetService2();                             // slot 25, 0x0042F940
    virtual void *GetService3();                             // slot 26 (folded getter of +0x78)
    virtual Fesl::SystemService *GetService6();              // slot 27, 0x005CF910
    virtual void *GetService12();                            // slot 28, 0x0042F990
    virtual void *GetService13();                            // slot 29, 0x00844FA0
    virtual void *GetService14();                            // slot 30, 0x0042F9A0
    virtual void *GetService15();                            // slot 31 (folded getter of +0xA8)

    Fesl::HostResolverImpl *hostResolver;  // +0x004
    Fesl::IdleListener *listeners[16];     // +0x008, idled by Idle; cleared by RemoveListener
    char macAddress[0x20];                 // +0x048
    unsigned lastIdleTick;                 // +0x068, GetTickCount() of the last Idle
    void *services[19];                    // +0x06C..+0x0B7
    void *managers[9];                     // +0x0B8..+0x0DB
    Fesl::AriesConnection *feslConnection; // +0x0DC
    TransactorImpl *feslTransactor;        // +0x0E0
    struct RegistrationTarget
    {
        int header;
        int value;
    };
    struct Registration
    {
        int key;
        const RegistrationTarget *target;
    };
    typedef eastl::fixed_map<int, Registration, 32, true, eastl::less<int>, Fesl::ContainerAllocator> Registrations;

    // The constructor (0x0042FE80) installs vftable 0x00AE19D0 at +0xE4 and +0xF8; the destructor (0x0042F830)
    // frees the vector's overflow storage and resets both to 0x00AE5558.
    Fesl::EndpointAddress feslFields;         // +0x0E4
    Fesl::AriesConnection *theaterConnection; // +0x0F0, the theater connection (0x00430100)
    TransactorImpl *theaterTransactor;        // +0x0F4 (its +0x33C0 member is used by 0x00431E50 and 0x00434AF0)
    Fesl::EndpointAddress theaterFields;      // +0x0F8
    // 0x50-byte deferred call record: 0x00428900 points data at payload and calls callback with the record.
    struct DeferredCall
    {
        unsigned header[6];
        void *data;                              // +0x18
        unsigned payload[12];                    // +0x1C
        void(__cdecl *callback)(DeferredCall *); // +0x4C
    };
    // +0x104: begin/end/capacity, overflow allocator, pool begin, then eight inline records.
    eastl::fixed_vector<DeferredCall, 8, true, Fesl::ContainerAllocator> deferredCalls;
    Registrations registrations; // +0x398, with its sentinel at +0x39C
    int reserved760;
};

typedef char ServiceHubImpl_off_services[offsetof(ServiceHubImpl, services) == 0x6C ? 1 : -1];
typedef char ServiceHubImpl_off_managers[offsetof(ServiceHubImpl, managers) == 0xB8 ? 1 : -1];
typedef char ServiceHubImpl_off_deferredCalls[offsetof(ServiceHubImpl, deferredCalls) == 0x104 ? 1 : -1];
typedef char ServiceHubImpl_off_registrations[offsetof(ServiceHubImpl, registrations) == 0x398 ? 1 : -1];
typedef char ServiceHubImpl_size[sizeof(ServiceHubImpl) == 0x764 ? 1 : -1];

extern ServiceHubImpl *DAT_00C1D9E4;
