// Candidate for 0x006AB040 CCCreature::OnAttackImpactReactionEvent.

namespace std {
class wstring {
public:
    wchar_t* bufPtr;
    unsigned int length;
    unsigned int capacity;
    wchar_t buf[8];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, unsigned int start);
};
}

class CCCreature {
public:
    void* GetMainHandAttackRecord();
    void* GetOffHandAttackRecord();
    bool PlayMissEvadeReaction(void* event, void* handRecord);
    void OnAttackImpactReactionEvent(void* event);
};

// FUNCTION: 0x006AB040
void CCCreature::OnAttackImpactReactionEvent(void* event)
{
    bool useMain = true;
    if (event != 0)
    {
        std::wstring name(*(const wchar_t**)((char*)event + 0x1c));
        if (((ECBase::ECString*)&name)->Find(L"Left", 0) != -1)
            useMain = false;
    }
    void* handRecord;
    if (useMain)
        handRecord = GetMainHandAttackRecord();
    else
        handRecord = GetOffHandAttackRecord();
    PlayMissEvadeReaction(event, handRecord);
}
