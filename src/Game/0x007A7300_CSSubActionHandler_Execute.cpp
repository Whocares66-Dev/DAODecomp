// Candidate for 0x007A7300 CSSubActionHandler::Execute.

#include "SubAction.h"  // verified class header (tools/adopt.py)
class Stub {
public:
    float GetFloat_0xC();
};

class ClampedUnitFloat {
public:
    void SetValue(float value);
};

class Core {
public:
    int pad[4];
    template <class T>
    bool VectorContains(const T &value);
};

class CSSubActionHandler {
public:
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual int Execute(void *owner, SubAction *subAction);
    int pad0[0x11];
    void **handlers;
    void **commandSteps;
    Core progressTypes;
    void StoreProgress(void *progress, void *subAction, int result);
};

// FUNCTION: 0x007A7300
int CSSubActionHandler::Execute(void *owner, SubAction *subAction)
{
    int result = -1;
    if (subAction != 0 && owner != 0) {
        int id = subAction->type;
        if (handlers[id] != 0) {
            int *st = (int *)((int (__thiscall *)(void *))(*(void ***)owner)[0x5D])(owner);
            if (st != 0 && subAction->elapsedMs == 0) {
                if (st[0] == 0 ||
                    ((Stub *)(st + 1))->GetFloat_0xC() == 0.0f ||
                    ((Stub *)(st + 1))->GetFloat_0xC() == 1.0f ||
                    progressTypes.VectorContains<unsigned int>(id)) {
                    st[0] = id;
                    ((ClampedUnitFloat *)st)->SetValue(0.0f);
                } else {
                    *(unsigned char *)(st + 5) = 1;
                }
            }
            result = ((int (__thiscall *)(CSSubActionHandler *, void *, void *))handlers[id])(this, subAction, owner);
            if (st != 0 && progressTypes.VectorContains<unsigned int>(id) == true) {
                StoreProgress(st, subAction, result);
            }
        }
    }
    return result;
}
