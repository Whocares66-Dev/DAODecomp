// Candidate for 0x00694880 GameMode::UpdateIdleCursor. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

struct AxisPairResult {
    int x;
    int y;
    __forceinline bool operator!=(const AxisPairResult& o) const { return x != o.x || y != o.y; }
};

class Input {
public:
    static Input* Get();
    int* AxisPair(int* out, int* key);
};

class CursorHost {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(const std::wstring& s);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    CursorHost* GetCursorHost() { return unkC8; }
    int pad0[0xc8 / 4];
    CursorHost* unkC8;
};

class GameMode {
public:
    int pad0[0x74 / 4];
    float idleTime;
    AxisPairResult lastAxis;
    static float s_idleCursorSeconds;
    __forceinline int GetLastX() const { return lastAxis.x; }
    __forceinline int GetLastY() const { return lastAxis.y; }
    void UpdateIdleCursor(float dt);
};

// FUNCTION: 0x00694880
void GameMode::UpdateIdleCursor(float dt)
{
    int axis = 0x2b;
    AxisPairResult p;
    Input::Get()->AxisPair((int*)&p, &axis);
    bool changed = (p.x != GetLastX() || p.y != GetLastY());
    if (changed) {
        idleTime = 0.0f;
        std::wstring s(L"standard");
        EclipseGame::Get()->GetCursorHost()->vf3C(s);
    } else {
        dt = idleTime + dt;
        idleTime = dt;
        if (dt > 3.0f) {
            std::wstring s(L"hidden_cursor");
            EclipseGame::Get()->GetCursorHost()->vf3C(s);
        }
    }
    lastAxis = p;
}
