// Candidate for 0x007C4910 CCWayPoint::RequestAILevelUpdate. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    virtual void RequestAILevelUpdate(int ignored);
};

class CCWayPoint : public CCObject {
public:
    virtual void RequestAILevelUpdate(unsigned int arg);
    void UpdateMapNoteList();
};

// FUNCTION: 0x007C4910
void CCWayPoint::RequestAILevelUpdate(unsigned int arg)
{
    CCObject::RequestAILevelUpdate(arg);
    UpdateMapNoteList();
}
