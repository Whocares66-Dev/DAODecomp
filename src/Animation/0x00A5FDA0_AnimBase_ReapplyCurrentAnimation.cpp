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
    virtual ~AnimBase();
    char pad0[0x13c - 4];
    int currentAnimId;

    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion);
    void ReapplyCurrentAnimation();
};

// FUNCTION: 0x00A5FDA0
void AnimBase::ReapplyCurrentAnimation()
{
    int animId = currentAnimId;
    {
        std::wstring treeName(L"");
        std::wstring name(L"");
        SetCurrentAnimation(0, 1.0f, 2.5f, 0.0f, &name, &treeName, true);
    }
    {
        std::wstring treeName(L"");
        std::wstring name(L"");
        SetCurrentAnimation(animId, 1.0f, -1.0f, 0.0f, &name, &treeName, true);
    }
}
