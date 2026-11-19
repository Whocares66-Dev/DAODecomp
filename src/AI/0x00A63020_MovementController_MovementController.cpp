// Candidate for 0x00A63020 MovementController::~MovementController. Check: python tools/daocheck.py <this file>

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

class MovementPath {
public:
    void Free();
};

class MovementAnimController {
public:
    virtual ~MovementAnimController();
};

class MovementParameters {
public:
    char pad0[0x50];
    ~MovementParameters();
};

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
