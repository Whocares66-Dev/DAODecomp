// Candidate for 0x00696060 CCCreature::SkipToStateLoop.

class GdaTables {
public:
    static int __cdecl GetAnimState(int animId);
    static int __cdecl GetAnimTransitionTo(unsigned int animId);
};

class CCObject {
public:
    unsigned char IsAnimationLooping(int animId);
};

class CCCreature : public CCObject {
public:
    int SkipToStateLoop(int from, int to);
};

// FUNCTION: 0x00696060
int CCCreature::SkipToStateLoop(int from, int to)
{
    int s1 = GdaTables::GetAnimState(from);
    int s2 = GdaTables::GetAnimState(to);
    if (s1 == s2 && s1 != 0 && IsAnimationLooping(to) == 0)
    {
        int i = 0;
        do
        {
            to = GdaTables::GetAnimTransitionTo(to);
            if (IsAnimationLooping(to) != 0)
            {
                return to;
            }
            i = i + 1;
        } while (i < 5);
    }
    return to;
}
