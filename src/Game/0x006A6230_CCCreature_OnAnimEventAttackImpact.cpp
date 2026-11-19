// Candidate for 0x006A6230 CCCreature::OnAnimEventAttackImpact.

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, int start);
};
}

class CCCreature {
public:
    char pad0[0x120];
    void* GetMainHandAttackRecord();
    void* GetOffHandAttackRecord();
    void RaiseAttackImpact(void* swing, void* impact);
    void OnAnimEventAttackImpact(void* event);
};

// FUNCTION: 0x006A6230
void CCCreature::OnAnimEventAttackImpact(void* event)
{
    bool useMain = true;
    if (event != 0)
    {
        std::wstring s(*(const wchar_t**)((char*)event + 0x1c));
        if (((ECBase::ECString*)&s)->Find(L"Left", 0) != -1)
            useMain = false;
    }
    void* impact;
    if (useMain)
        impact = GetMainHandAttackRecord();
    else
        impact = GetOffHandAttackRecord();
    RaiseAttackImpact(event, impact);
}
