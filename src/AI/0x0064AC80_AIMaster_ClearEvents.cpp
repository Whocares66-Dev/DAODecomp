class AIEvent {
public:
    virtual void Release(int freeMemory);
    int pad4[4];
    int type;
    void* data;
};

#include "AIEventList.h"


#include "AIMaster.h"


// FUNCTION: 0x0064AC80
void AIMaster::ClearEvents()
{
    AIEventList* q = &eventQueue;
    while (!q->IsEmpty()) {
        AIEvent* e = (AIEvent*)q->PopFront();
        int type = e->type;
        AIEvent* ev = e;
        if (type == 0xb) {
            ProcessEvent(&ev);
        } else {
            DeleteEventData(type, e->data);
            e->Release(1);
        }
    }
}
