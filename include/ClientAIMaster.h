#pragma once
// sizeof 0x60 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Core/ListQueue.h"
#include <string>
#include <stddef.h>
class CVirtualMachineScript;
class CGameObject;
class CAIEvent;
class ObjectTimer;

class ClientAIMaster
{
  public:
    int AddEventDeltaTime(int days, int ms, int caller, int target, int kind,
                          CVirtualMachineScript *state);                  // 0x0064A230
    int AddObject(CGameObject *object);                         // 0x00649BE0
    void AppendCommaText(const ECBase::ECString &text);  // 0x006D3970
    ClientAIMaster();                                    // 0x00649B30
    void DiscardDelayedPayload(int kind, CVirtualMachineScript *payload); // 0x00649990
    void FlushDeferredRemovals();                        // 0x00649C80
    int IsFrontEventDue(int day, int time);              // 0x006499D0
    CAIEvent *PopFrontEvent();                               // 0x00649A20
    int UnregisterObject(CGameObject *object);                  // 0x00649C30
    void Update();                                       // 0x0064A2D0
    void UpdateObjectsPaused();                          // 0x0064A100
    ~ClientAIMaster();                                   // 0x00649A40
    int AddEventNow(int day, int time, int caller, int target, int kind,
                    CVirtualMachineScript *state); // 0x00649E40
    int AddEventLater(int day, int time, int caller, int target, int kind,
                      CVirtualMachineScript *state); // 0x00649FA0
    // The address library's name; AddEventLater 0x0064A0B6 calls it with ecx =
    // &delayedEvents (the list is its this).
    template <class T>
    typename ECBase::ECList<T>::Cursor InsertListElementAfter(
        const T &value,
        const typename ECBase::ECList<T>::Cursor &position); // 0x00649CF0

    Core::ListQueue<unsigned int> objectIds;           // +0x0 structs.csv
    ECBase::ECList<unsigned int>::Cursor walkCursor;   // +0x10: Update 0x0064A2D0 walks objectIds with it (GetFirst
                                                       // / GetNext_0xC take &walkCursor)
    ECBase::ECDynArray<unsigned int> deferredRemovals; // +0x1C structs.csv
    ECBase::ECString scriptNames;                      // +0x2C
    Core::ListQueue<CAIEvent *> delayedEvents;         // +0x48 structs.csv
    ObjectTimer *timer;                                // +0x58
    unsigned char walking;                             // +0x5C structs.csv
    char pad_005D[0x3];                                // +0x5D to the end, nothing proves a field
};
typedef char ClientAIMaster_off_objectIds[offsetof(ClientAIMaster, objectIds) == 0x0 ? 1 : -1];
typedef char ClientAIMaster_off_walkCursor[offsetof(ClientAIMaster, walkCursor) == 0x10 ? 1 : -1];
typedef char ClientAIMaster_off_deferredRemovals[offsetof(ClientAIMaster, deferredRemovals) == 0x1C ? 1 : -1];
typedef char ClientAIMaster_off_scriptNames[offsetof(ClientAIMaster, scriptNames) == 0x2C ? 1 : -1];
typedef char ClientAIMaster_off_delayedEvents[offsetof(ClientAIMaster, delayedEvents) == 0x48 ? 1 : -1];
typedef char ClientAIMaster_off_timer[offsetof(ClientAIMaster, timer) == 0x58 ? 1 : -1];
typedef char ClientAIMaster_off_walking[offsetof(ClientAIMaster, walking) == 0x5C ? 1 : -1];
typedef char ClientAIMaster_size[sizeof(ClientAIMaster) == 0x60 ? 1 : -1];
