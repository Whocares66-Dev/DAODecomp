// best attempt, score 0 (0 = match), Claude Haiku (subscription): score 56 (52 bytes differ, first at +0). Shape: ctor EffectMatcherVector(0) on this (ecx=this, push 0, ret 4), then struct {int p1; int p2; int unk8; uchar p3} built from the 3 args, PushBack(this,&rec), return this, ret 0xc. Missing: the EH frame (push -1 / __ehhandler / fs:[0]) and /GS cookie, plus the state store [esp+0x24]=0 between the rec stores and PushBack. Tried: (1) plain struct: no frame (score 56); (2) struct with inline empty dtor: still no frame; (3) out-of-line dtor ~EffectFilterRec(): frame and cookie appear, state store, but the original has no dtor call or state reset at the end (score 82); (4) ctor plus inline empty dtor: no frame. Suspect: a local with a non-empty dtor whose call is elided in the original, not reproduced. Not an LTCG case (ecx=this on entry). Name check not reached: the function is a ScriptBackend member returning this, so the name is not the problem here.
class EffectMatcherVector {
public:
    EffectMatcherVector(unsigned int count);
    ~EffectMatcherVector();
    void PushBack(void* item);
};

class EffectFilter : public EffectMatcherVector {
public:
    EffectFilter(int param1, int param2, unsigned char param3);
};

struct EffectFilterRec {
    int param1;
    int param2;
    unsigned char param3;
};

// FUNCTION: 0x006741E0
EffectFilter::EffectFilter(int param1, int param2, unsigned char param3) : EffectMatcherVector(0)
{
    EffectFilterRec rec;
    rec.param1 = param1;
    rec.param2 = param2;
    rec.param3 = param3;
    PushBack(&rec);
}
