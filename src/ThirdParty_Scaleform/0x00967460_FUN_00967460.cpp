struct State {
    void FUN_0094D540();
};

struct GFxMovieRoot {
    char pad0[0xa18];
    State unkA18;
};

struct ScaleformEntry;
struct ScaleformContainer {
    ScaleformEntry* entries;
    unsigned count;
    void FUN_009DB720();
};

struct GFxSprite {
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15();
    virtual void vfunction16();
    virtual GFxMovieRoot* vfunction17();

    char pad4[0xa0];
    ScaleformContainer container;
    char padAC[4];
    int unkB0;
    unsigned unkB4;

    int FUN_00965D30();
    void FUN_00965F20(unsigned frame);
    void FUN_00966FD0(unsigned frame, bool intermediate, bool filter, int value);
    void FUN_00967460(int frame);
};

__forceinline void Rewind(GFxSprite* sprite, unsigned current, unsigned target)
{
    for (; current > target; --current)
        sprite->FUN_00965F20(current);
}

__forceinline void Advance(GFxSprite* sprite, unsigned current, unsigned target)
{
    while (++current < target)
        sprite->FUN_00966FD0(current, true, false, 4);
}

// Moves to the clamped frame and refreshes the sprite after a frame change.
// FUNCTION: 0x00967460
void GFxSprite::FUN_00967460(int frame)
{
    int last = FUN_00965D30() - 1;
    if (frame < last)
        last = frame;
    unsigned target = last < 0 ? 0 : last;
    unsigned current = unkB4;
    if (target < current) {
        Rewind(this, current, target);
        unkB4 = target;
        FUN_00966FD0(target, false, true, 4);
        vfunction17()->unkA18.FUN_0094D540();
        container.FUN_009DB720();
    } else if (target > current) {
        Advance(this, current, target);
        unkB4 = target;
        FUN_00966FD0(target, false, false, 4);
        vfunction17()->unkA18.FUN_0094D540();
        container.FUN_009DB720();
    }
    unkB0 = 1;
}
