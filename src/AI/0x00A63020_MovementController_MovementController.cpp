// Candidate for 0x00A63020 MovementController::~MovementController. Check: python tools/daocheck.py <this file>

#include "MovementParameters.h"  // verified class header (tools/adopt.py)
#include "MovementAnimController.h"  // verified class header (tools/adopt.py)
// Isolate helper declarations duplicated by the verified path header.
#define MovementParameters MovementPathParameters
#define Vector3 MovementPathVector3
#include "MovementPath.h"  // verified class header (tools/adopt.py)
#undef Vector3
#undef MovementParameters
namespace ECMemory {
void __cdecl operator_delete(void* p);
}






class MovementController {
public:
    virtual ~MovementController();
    char pad0[0xc];
    MovementPath* path;
    MovementPath* primaryPath;
    MovementPath* alternatePath;
    bool alternateInUse;
    char pad1[0x20 - 0x1d];
    MovementParameters parameters;
    MovementAnimController* animationController;
};

// FUNCTION: 0x00A63020
MovementController::~MovementController()
{
    MovementPath* p = primaryPath;
    if (p != 0) {
        p->Free();
        ECMemory::operator_delete(p);
        primaryPath = 0;
    }
    MovementPath* a = alternatePath;
    if (a != 0) {
        a->Free();
        ECMemory::operator_delete(a);
        alternatePath = 0;
    }
    MovementAnimController* c = animationController;
    if (c != 0) {
        delete c;
        animationController = 0;
    }
}
