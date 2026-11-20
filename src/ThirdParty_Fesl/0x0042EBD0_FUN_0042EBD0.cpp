class ServiceHubImpl { public: void Idle(); };
namespace ResultType { typedef struct { virtual void f0(); virtual int f1(); } Type; }
namespace InterfaceType { typedef struct { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual ResultType::Type* f5(); } Type; }
extern ServiceHubImpl* DAT_00C1D9E4;
extern bool DAT_00C1D9FE;
extern InterfaceType::Type* DAT_00C1DA08;
extern void* DAT_00C1DA20;
void __fastcall FUN_004323C0(void*);
namespace DirtySDK { void NetConnIdle(); }
// Runs the service hub and network idle processing.
// FUNCTION: 0x0042EBD0
void FUN_0042EBD0() {
    ServiceHubImpl* hub = DAT_00C1D9E4;
    DAT_00C1D9FE = true;
    if (DAT_00C1DA20) FUN_004323C0(DAT_00C1DA20);
    else {
        if (!hub) { DAT_00C1D9FE = false; return; }
        if (!(DAT_00C1DA08->f5()->f1() & 2)) DirtySDK::NetConnIdle();
    }
    if (hub) hub->Idle();
    DAT_00C1D9FE = false;
}


