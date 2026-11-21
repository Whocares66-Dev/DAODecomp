#include "CAIEvent.h"

typedef CAIEvent AIEvent;

class AIMaster {
public:
    void ProcessEvent(AIEvent** ev);
    int DeliverNow(ObjectId callerId, ObjectId targetId, int kind, void* data);

private:
    __forceinline void Send(CAIEvent* ev, void* data);
};

static __forceinline CAIEvent* InitEvent(CAIEvent* ev, ObjectId callerId, ObjectId targetId, int kind)
{
    volatile CAIEvent* fields = ev;
    fields->dueDay = 0;
    fields->dueMilliseconds = 0;
    fields->callerId = callerId;
    fields->targetId = targetId;
    fields->kind = kind;
    return ev;
}

__forceinline void AIMaster::Send(CAIEvent* ev, void* data)
{
    ev->data = data;
    ProcessEvent(&ev);
}

// FUNCTION: 0x0064AD80
int AIMaster::DeliverNow(ObjectId callerId, ObjectId targetId, int kind, void* data)
{
    Send(InitEvent(new CAIEvent(), callerId, targetId, kind), data);
    return 1;
}
