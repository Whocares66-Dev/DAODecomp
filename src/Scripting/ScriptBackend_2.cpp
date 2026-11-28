class EffectMatcherVector
{
  public:
    EffectMatcherVector(unsigned int count);
    ~EffectMatcherVector();
    void PushBack(void *item);
};

class EffectFilter : public EffectMatcherVector
{
  public:
    EffectFilter(int param1, int param2, unsigned char param3);
};

struct EffectFilterRec
{
    int param1;
    int param2;
    unsigned char param3;
};

// From src/Scripting/0x006741E0_ScriptBackend_MakeEffectFilter.cpp
// FUNCTION: 0x006741E0
EffectFilter::EffectFilter(int param1, int param2, unsigned char param3) : EffectMatcherVector(0)
{
    EffectFilterRec rec;
    rec.param1 = param1;
    rec.param2 = param2;
    rec.param3 = param3;
    PushBack(&rec);
}
