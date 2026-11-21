// Candidate for 0x00A6DD60 InclineController::InclineController. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InclineController {
public:
    InclineController();
    virtual ~InclineController();
    float unk4;
    float unk8;
};

// FUNCTION: 0x00A6DD60
InclineController::InclineController() {
    unk4 = 0.0f;
    unk8 = 0.0f;
}
