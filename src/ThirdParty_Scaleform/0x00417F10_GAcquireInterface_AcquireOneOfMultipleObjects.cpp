class GWaitable;
namespace EntryInterface { class Type; }
class GEvent { public: int data[15]; GEvent(bool,bool) throw(); ~GEvent() throw(); bool Wait(unsigned) throw(); };
void FUN_00417ED0(void*);
unsigned FUN_00416F00(EntryInterface::Type**, unsigned);
unsigned __int64 FUN_0041A9D0() throw();
class WaitHandlerList { public: GWaitable** items; unsigned count; GEvent* event; int unkC; bool FUN_004174D0(void (*)(void*)) throw(); void FUN_00417520(void*) throw(); };
class GAcquireInterface { public: static int AcquireOneOfMultipleObjects(GWaitable**, unsigned, unsigned); };
// FUNCTION: 0x00417F10
int GAcquireInterface::AcquireOneOfMultipleObjects(GWaitable** objects, unsigned count, unsigned timeout) {
    int result = FUN_00416F00((EntryInterface::Type**)objects, count);
    if (result != -1) return result;
    if (!timeout) return -1;
    struct Storage { int data[15]; } storage;
    GEvent* event = (GEvent*)&storage;
    event->GEvent::GEvent(false, false);
    WaitHandlerList list;
    list.items = objects; list.count = count; list.event = event; list.unkC = 0;
    if (!list.FUN_004174D0(FUN_00417ED0)) { event->GEvent::~GEvent(); return 0; }
    result = FUN_00416F00((EntryInterface::Type**)objects, count);
    if (result != -1) { list.FUN_00417520((void*)FUN_00417ED0); event->GEvent::~GEvent(); return result; }
    unsigned __int64 start = 0;
    unsigned remaining = timeout;
    if (timeout != -1) start = FUN_0041A9D0();
    result = FUN_00416F00((EntryInterface::Type**)objects, count);
    if (result == -1 && event->Wait(timeout)) do {
        result = FUN_00416F00((EntryInterface::Type**)objects, count);
        if (result != -1) break;
        if (timeout != -1) {
            unsigned elapsed = (unsigned)(FUN_0041A9D0() - start);
            if (elapsed >= timeout) break;
            remaining = timeout - elapsed;
        }
    } while (event->Wait(remaining));
    list.FUN_00417520((void*)FUN_00417ED0);
    event->GEvent::~GEvent();
    return result;
}




