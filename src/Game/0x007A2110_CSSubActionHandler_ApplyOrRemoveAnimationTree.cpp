// Candidate for 0x007A2110 CSSubActionHandler::ApplyOrRemoveAnimationTree.

#include "CSubActionController.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wstring& other);
    ~wstring();
};
}

// Supplement the shared declaration with the two nonvirtual accessors used here.
// This adds no data members or virtual slots to CDataArrays.
#include "SubAction.h"  // verified class header (tools/adopt.py)

class CCCreature {
public:
    void ApplyAnimationTree(int kind, std::wstring *name, bool flag);
    void RemoveTemporaryAnimationTrees();
};

class CSubActionOwner {
public:
    virtual void *vf00();
    virtual void *vf04();
    virtual void *vf08();
    virtual void *vf0C();
    virtual CCCreature *vf10();
};

class CSSubActionHandler : public CSubActionController {
public:
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual int Execute(void* owner, SubAction* subAction);
    int ApplyOrRemoveAnimationTree(void *subAction, void *owner);
};

// FUNCTION: 0x007A2110
int CSSubActionHandler::ApplyOrRemoveAnimationTree(void *subAction, void *owner)
{
    bool abStack[4];
    CCCreature *creature = ((CSubActionOwner *)owner)->vf10();
    int kind;
    SubAction *sa = (SubAction *)subAction;
    if (creature == 0) {
        return -1;
    }
    std::wstring name(*(std::wstring*)sa->data->GetString(0));
    kind = sa->data->GetInteger(1);
    bool remove = sa->data->GetFlag(0) == 1;
    CDataArrays *arrays = sa->data;
    abStack[0] = arrays->GetFlag(1) == 1;
    if (!remove) {
        creature->ApplyAnimationTree(kind, &name, abStack[0]);
    } else {
        creature->RemoveTemporaryAnimationTrees();
    }
    return 1;
}
