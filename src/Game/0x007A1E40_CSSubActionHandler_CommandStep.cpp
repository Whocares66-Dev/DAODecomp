// Candidate for 0x007A1E40 CSSubActionHandler::CommandStep.

class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CSSubActionHandler {
public:
    int pad0[0x13];
    void **commandSteps;
    int CommandStep(void *subAction, void *owner);
};

// FUNCTION: 0x007A1E40
int CSSubActionHandler::CommandStep(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    int idx = sa->arrays->GetInteger(0);
    void *fn = commandSteps[idx];
    if (fn != 0) {
        ((int (__thiscall *)(CSSubActionHandler *, void *, void *))fn)(this, subAction, owner);
    }
    return 1;
}
