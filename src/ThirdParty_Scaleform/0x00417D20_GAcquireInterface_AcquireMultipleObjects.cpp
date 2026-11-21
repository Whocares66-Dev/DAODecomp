class GWaitable; struct Element; struct Object;
namespace GMemory { void __stdcall Free(void*); }
struct Storage { Element** items; Element* local[32]; void* FUN_00416E40(Element**, unsigned); };
bool FUN_00416E90(Object**, unsigned);
void FUN_00417CE0(void*);
unsigned __int64 FUN_0041A9D0() throw();
class GEvent { public: int data[15]; GEvent(bool,bool) throw(); ~GEvent() throw(); bool Wait(unsigned) throw(); };
class WaitHandlerList { public: GWaitable** items; unsigned count; GEvent* event; Element** unkC; bool FUN_004174D0(void (*)(void*)) throw(); void FUN_00417520(void*) throw(); };
class GAcquireInterface { public: static bool AcquireMultipleObjects(GWaitable**, unsigned, unsigned); };
// FUNCTION: 0x00417D20
bool GAcquireInterface::AcquireMultipleObjects(GWaitable** objects, unsigned count, unsigned timeout) {
    Storage storage;
    storage.FUN_00416E40((Element**)objects, count);
    if (FUN_00416E90((Object**)storage.items, count)) {
        if (storage.items != storage.local) GMemory::Free(storage.items);
        return true;
    }
    if (!timeout) {
        if (storage.items != storage.local) GMemory::Free(storage.items);
        return false;
    }
    struct EventStorage { int data[15]; } eventStorage;
    GEvent* event = (GEvent*)&eventStorage;
    event->GEvent::GEvent(false, false);
    WaitHandlerList list;
    list.items = objects; list.count = count; list.event = event; list.unkC = storage.items;
    if (!list.FUN_004174D0(FUN_00417CE0)) {
        event->GEvent::~GEvent();
        if (storage.items != storage.local) GMemory::Free(storage.items);
        return false;
    }
            if (FUN_00416E90((Object**)storage.items, count)) {
                list.FUN_00417520((void*)FUN_00417CE0);
                event->GEvent::~GEvent();
                if (storage.items != storage.local) GMemory::Free(storage.items);
                return true;
            }
            bool result = false;
            unsigned __int64 start = 0;
            unsigned remaining = timeout;
            if (timeout != -1) start = FUN_0041A9D0();
            if (event->Wait(timeout)) do {
                if (FUN_00416E90((Object**)storage.items, count)) { *(volatile bool*)&result = true; break; }
                if (timeout != -1) {
                    unsigned elapsed = (unsigned)(FUN_0041A9D0() - start);
                    if (elapsed >= timeout) break;
                    remaining = timeout - elapsed;
                }
            } while (event->Wait(remaining));
            list.FUN_00417520((void*)FUN_00417CE0);
            event->GEvent::~GEvent();
            if (storage.items != storage.local) GMemory::Free(storage.items);
            return result;
}

