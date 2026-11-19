// Candidate for 0x007A1AE0 SubAction::RemainingMs.

class SubAction {
public:
    static int __stdcall RemainingMs(SubAction* self);
    char pad0[0xC];
    int elapsedMs;
    char pad1[0x4];
    int durationMs;
};

// FUNCTION: 0x007A1AE0
int __stdcall SubAction::RemainingMs(SubAction* self)
{
    if (self != 0 && self->durationMs > 0) {
        return self->durationMs - self->elapsedMs;
    }
    return 0;
}
