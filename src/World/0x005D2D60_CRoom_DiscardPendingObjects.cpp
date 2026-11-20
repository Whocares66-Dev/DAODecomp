// best attempt, score 0 (0 = match), coordinator, from a run that did not finish (stopped: pipeline stopped by the coordinator (restart))
// Candidate for 0x005D2D60 CRoom::DiscardPendingObjects.

namespace Multithreading {
class Event {
public:
    bool Wait(unsigned int timeoutMs);
};
}

namespace Core {
template<class T>
struct VectorStandIn {
    int pad[4];
    void VectorClear(unsigned int);
    void GetVectorRange(void* outBegin, void* outEnd);
};
}

class Holder {
public:
    virtual void Release(int flags);
};

class Entry {
public:
    int pad0[0x18 / 4];
    Holder* holder;  // +0x18
};

class CRoom {
public:
    virtual ~CRoom() {}
    void DiscardPendingObjects(void* layout);
    void DeleteObjectTasks();
    int pad0[0x2E0 / 4 - 1];                       // +0x04 .. +0x2DF
    Multithreading::Event pendingEvent;            // +0x2E0
    Core::VectorStandIn<int> pendingRange;         // +0x2E4
    int pad1[(0x324 - 0x2F4) / 4];
    void** modelHandles;                           // +0x324
    int pad2[(0x348 - 0x328) / 4];
    Core::VectorStandIn<int> pendingObjects;       // +0x348
    int pad3[(0x368 - 0x358) / 4];
    unsigned char objectsPending;                  // +0x368
};

// FUNCTION: 0x005D2D60
void CRoom::DiscardPendingObjects(void* layout)
{
    pendingObjects.VectorClear(0);
    modelHandles = 0;
    if (objectsPending != 0) {
        pendingEvent.Wait(0xffffffff);
        objectsPending = 0;
        void* begin;
        void* end;
        pendingRange.GetVectorRange(&begin, &end);
        Entry** p = *(Entry** volatile*)&begin;
        Entry** last = *(Entry** volatile*)&end;
        while (p < last) {
            if (*p != 0) {
                Holder* h = (*(Entry* volatile*)p)->holder;
                if (h != 0) {
                    h->Release(1);
                }
            }
            ++p;
        }
    }
    DeleteObjectTasks();
}

