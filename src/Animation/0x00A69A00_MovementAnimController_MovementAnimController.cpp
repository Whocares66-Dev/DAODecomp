// Candidate for 0x00A69A00 MovementAnimController::~MovementAnimController.

#include "InclineController.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class AnimBase {
public:
    virtual void unk00();
};

class LeanController {
public:
    virtual ~LeanController();
};



class MovementAnimController {
public:
    virtual ~MovementAnimController();
    char pad0[0x10 - 4];
    AnimBase* animBase;
    LeanController* lean;
    InclineController* incline;
    char pad1[0x140 - 0x1C];
    std::wstring movementTreeName;
    std::wstring combatTreeName;
};

// FUNCTION: 0x00A69A00
MovementAnimController::~MovementAnimController()
{
    if (lean) {
        delete lean;
        lean = 0;
    }
    if (incline) {
        delete incline;
        incline = 0;
    }
}
