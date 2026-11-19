// Candidate for 0x007EAC30 CCVisualEffect::AdvancePhase.

class CCVisualEffect {
public:
    char pad1[0x444];
    int phase; // +0x444
    bool SetPhase(int phase);
    void StopPhaseAnimation(unsigned short animationId);
    void FadeOutPhaseAnimation(unsigned short animationId);
    int AdvancePhase();
};

// FUNCTION: 0x007EAC30
int CCVisualEffect::AdvancePhase()
{
    int p = phase;
    bool ok;
    if (p == 0) {
        ok = SetPhase(1);
        if (ok) goto done;
        goto stage2;
    }
    if (p != 1) goto stage3;
stage2:
    ok = SetPhase(2);
    if (ok == 1) {
        StopPhaseAnimation(500);
        goto done;
    }
    if (ok) goto done;
stage3:
    if (p == 0 || p == 1 || p == 2) {
        ok = SetPhase(3);
        if (ok == 1) {
            StopPhaseAnimation(500);
            StopPhaseAnimation(0x1f6);
            goto done;
        }
        if (ok) goto done;
    }
    if (p == 0 || p == 1 || p == 3 || p == 2) {
        ok = SetPhase(4);
        if (ok == 1) {
            StopPhaseAnimation(500);
            StopPhaseAnimation(0x1f6);
            FadeOutPhaseAnimation(0x1f5);
            goto done;
        }
        if (ok) goto done;
    }
    phase = 5;
done:
    return phase;
}
