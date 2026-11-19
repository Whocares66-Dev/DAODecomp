// Candidate for 0x007A2110 CSSubActionHandler::ApplyOrRemoveAnimationTree.

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wstring& other);
    ~wstring();
};
}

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

class CDataArrays {
public:
    std::wstring *GetString(unsigned int index);
    int GetInteger(unsigned int index);
    int GetFlag(unsigned int index);
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CSubActionController {
public:
    virtual ~CSubActionController();
    virtual void Initialize() = 0;
    virtual void Execute() = 0;
};

class CSSubActionHandler : public CSubActionController {
public:
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();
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
    std::wstring name(*sa->arrays->GetString(0));
    kind = sa->arrays->GetInteger(1);
    bool remove = sa->arrays->GetFlag(0) == 1;
    CDataArrays *arrays = sa->arrays;
    abStack[0] = arrays->GetFlag(1) == 1;
    if (!remove) {
        creature->ApplyAnimationTree(kind, &name, abStack[0]);
    } else {
        creature->RemoveTemporaryAnimationTrees();
    }
    return 1;
}
