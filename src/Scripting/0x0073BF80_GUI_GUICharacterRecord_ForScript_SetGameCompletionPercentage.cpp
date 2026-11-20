class CScriptTargetStub {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetCompletion(float value);
};

class ScriptBackend {
public:
    int pad0[0xc4 / 4];
    CScriptTargetStub sub;
    void ForScript_SetGameCompletionPercentage(float param_1);
};

static __forceinline float MaxF(float a, float b) { return a <= b ? b : a; }
static __forceinline float MinF(float a, float b) { return b <= a ? b : a; }

static __forceinline float Fix(float& p, float o)
{
    if (p <= 0.0f) {
        p = 0.0f;
    }
    if (100.0 <= p) {
        return 100.0f;
    }
    return MaxF(o, 0.0f);
}

// FUNCTION: 0x0073BF80
void ScriptBackend::ForScript_SetGameCompletionPercentage(float param_1)
{
    float v;
    if (param_1 > 0.0f) {
        v = param_1;
    } else {
        v = 0.0f;
    }
    if (v < 100.0) {
        if (param_1 > 0.0f) {
            v = param_1;
        } else {
            v = 0.0f;
        }
    } else {
        v = 100.0f;
    }
    sub.SetCompletion(v);
}
