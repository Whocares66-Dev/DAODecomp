// Candidate for 0x0074BB70 CCPlaceable::OnPositionChanged.

class CCObject {
public:
    void OnPositionChanged(int a1, int a2);
    void UpdateRoom();
};

// keeps its own CCPlaceable: C2352 'CCObject::OnPositionChanged' : illegal call of non-static member function
class CCPlaceable : public CCObject {
public:
    void OnPositionChanged(void* pos, int flag);
};

// FUNCTION: 0x0074BB70
void CCPlaceable::OnPositionChanged(void* pos, int flag)
{
    CCObject::OnPositionChanged((int)pos, flag);
    CCObject::UpdateRoom();
}
