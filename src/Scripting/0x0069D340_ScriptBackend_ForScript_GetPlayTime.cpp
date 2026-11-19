class GameTimer {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual float vfunc5();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    int pad0[0xb4 / 4];
    GameTimer* timer;
};

int _ftol2_sse();

class ScriptBackend {
public:
    int pad0[0x84 / 4];
    int unk84;
    int unk88;
    int ForScript_GetPlayTime();
};

// FUNCTION: 0x0069D340
int ScriptBackend::ForScript_GetPlayTime()
{
    EclipseGame* game = EclipseGame::Get();
    int now = (int)game->timer->vfunc5();
    int delta = now - unk84;
    unk84 = now;
    unk88 += delta;
    return unk88;
}
