#pragma once

#include "Fesl/FeslAlloc.h"
#include "Fesl/ListenerList.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/ConnectionManager.h"

namespace Fesl
{
class ConnectionListener;
class ConnectionStateMachine;
class ConnectionLifecycleListener;
class NameRequest;
class SessionSettings;

// Base table 0x00AE52F0. The constructor at 0x00433970 initializes
// two listener lists and two date-time values.
#pragma pack(push, 4)
class ConnectionManagerImpl : public ConnectionManager
{
  public:
    // 0x00433970; 0x00435AA0 passes the new dispatcher.
    explicit ConnectionManagerImpl(ConnectionStateMachine *dispatcher = 0);
    virtual void AddConnectionListener(ConnectionListener *);    // 0x00436290
    virtual void RemoveConnectionListener(ConnectionListener *); // 0x004332E0
    virtual int GetConnectionState() const;                      // 0x00431820
    virtual int vf03();                                          // 0x00431830: the dispatcher's +0x78
    virtual void vf04(int value); // 0x00432400: the dispatcher's +0x130, told to the state listeners (slot 2)
    virtual unsigned vf05();      // 0x00431810: the dispatcher's +0x130
    virtual void vf06(const SessionSettings *settings); // 0x00433340: into the session, then the active handler's vf14
    virtual void vf07(const char *text);        // 0x00432440: into the session's +0x8AC, then the active handler's vf18
    virtual void vf08();                        // 0x00432490: the active handler's slot 7
    virtual void vf09();                        // 0x00432640: the active handler's vf4C
    virtual void vf10();                        // 0x00432660: the active handler's vf50
    virtual void vf11();                        // 0x00432680: the active handler's vf54
    virtual void vf12();                        // 0x004324B0: the active handler's vf24
    virtual void vf13(int a, int b);            // 0x004324D0: the active handler's vf34
    virtual void vf14();                        // 0x004324F0: the active handler's vf10
    virtual void vf15(const char *value);       // 0x00432510: the active handler's vf3C
    virtual void vf16(const char *countryCode); // 0x00432530: the active handler's vf28
    virtual void vf17(bool value);              // 0x00432550: forwards to the dispatcher's active handler (slot 11)
    virtual void vf18();                        // 0x00432570: the active handler's vf30
    virtual void vf19(const char *info);        // 0x004325C0: the active handler's vf38(0, 0, info, 0)
    virtual void vf20(const char *nuid, const char *password,
                      char encrypted);             // 0x00432590: vf38(nuid, password, 0, encrypted)
    virtual void vf21(const NameRequest *request); // 0x00432600: the active handler's vf44
    virtual void vf22(const char *value);          // 0x004325E0: forwards to the dispatcher's active handler (slot 16)
    virtual void vf23(char *value);                // 0x00432620: the active handler's vf48
    virtual void vf24(int category, const char *message); // 0x00433E10: reports through the dispatcher
    virtual void vf25(int, int, int, int)                 // folded to 0x0041D430 (ret 0x10)
    {
    }
    virtual char *vf26();                  // 0x00431840: the dispatcher's text at +0x84
    virtual char *vf27();                  // 0x00431870: the dispatcher's text at +0x134
    virtual FeslDateTime *GetServerTime(); // 0x00431880: now plus serverTimeOffset, into serverTime
    // 0x004318B0: like GetServerTime but through _gmtime64/_mktime64 (local
    // zone, plus an hour under DST), into localServerTime.
    virtual FeslDateTime *GetLocalServerTime();
    virtual __int64 vf30();            // 0x004339E0: serverTimeOffset
    virtual char *vf31();              // 0x00431A10: the session settings' locale
    virtual ~ConnectionManagerImpl();  // 0x004339F0 (scalar deleting 0x00433DE0)
    virtual void RegisterStates() = 0; // registers the connection states with the dispatcher
    // 0x004319A0: serverTimeOffset = the given UTC time - now.
    virtual void SetServerTimeFields(int month, int day, int year, int hour, int minute, int second);
    virtual void SetServerTime(FeslDateTime *time); // 0x00431950: serverTimeOffset = time - now
    virtual int vf36() = 0;
    virtual void vf37() = 0;
    // Slots 38..40 are empty here and in DefaultConnectionManager (folded to 0x005BDCF0); 0x004323C0 calls vf40.
    virtual void vf38()
    {
    }
    virtual void vf39()
    {
    }
    virtual void vf40()
    {
    }

    // Clears listener from stateListeners (+0x48); called by ~TelemetryManagerImpl.
    void RemoveStateListener(ConnectionLifecycleListener *listener); // 0x00433310
    // 0x004323C0: network idle unless flag bit 1, the active handler's vf0C, then vf40 (called by 0x0042EBD0).
    void Tick();
    void AddStateListener(ConnectionLifecycleListener *listener); // 0x004362B0: adds listener to stateListeners (+0x48)
    // The registered state listeners (+0x48); 0x004340E0 and 0x00434B90 walk them.
    __forceinline ListenerList *GetStateListeners()
    {
        return &stateListeners;
    }
    SessionSettings *GetSessionSettings(); // 0x00431850: the session settings (+0x10 of the session)
    // 0x00433E30: ConnectionStateMachine::FUN_00433B10 when a dispatcher is set.
    void ReportError(int error, int severity, int category, const char *message);

    static __forceinline void *operator new(size_t size)
    {
        return FUN_0041E210(size);
    }
    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

  protected:
    ConnectionStateMachine *dispatcher;
    ListenerList listeners;
    ListenerList stateListeners;
    FeslDateTime serverTime;      // +0x88
    FeslDateTime localServerTime; // +0x94
    __int64 serverTimeOffset;     // +0xA0: seconds from the local clock to the server's
};

#pragma pack(pop)

typedef char ConnectionSize[sizeof(ConnectionManagerImpl) == 0xA8 ? 1 : -1];
} // namespace Fesl

// The connection manager DefaultConnectionManager::FUN_00435AA0 creates.
extern Fesl::ConnectionManagerImpl *DAT_00C1DA20;
Fesl::ConnectionManagerImpl *FUN_0041E260(); // 0x0041E260
