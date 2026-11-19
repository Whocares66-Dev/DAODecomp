// Candidate for 0x006A26D0 CCCreature::ChooseAmbientIdle.

class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
};

class CRules {
public:
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};

extern CRules* g_rules;

class GdaTables {
public:
    static int GetAnimTransitionTo(unsigned int animId);
};

class CCObject {
public:
    unsigned char IsAnimationLooping(int animId);
    void SetNextAnimation(int animId);
};

class CCCreature {
public:
    void ChooseAmbientIdle();
};

// FUNCTION: 0x006A26D0
void CCCreature::ChooseAmbientIdle()
{
    ScriptVariableTable* sb = (ScriptVariableTable*)((char*)this + 0x2E0);
    if (sb != 0)
    {
        union {
            int buf[4];
            float f;
        } u;
        u.buf[0] = 0;
        u.buf[1] = 1;
        int r = sb->ForScript_GetLocalInt(&u.buf[0]);
        if ((r & 1) > 0 && (r & 2) > 0)
        {
            u.buf[2] = 0;
            u.buf[3] = 3;
            int n = sb->ForScript_GetLocalInt(&u.buf[2]);
            u.f = 0.0f;
            if (n > 0 && g_rules->GetFloat(0xaa, n, 0x52be3c5e, &u.f) == true)
            {
                int v = (int)u.f;
                if (v >= 0)
                {
                    CCObject* obj = (CCObject*)this;
                    int i = 0;
                    unsigned char looping = obj->IsAnimationLooping(v);
                    while (looping == 0 && i < 5)
                    {
                        v = GdaTables::GetAnimTransitionTo(v);
                        i = i + 1;
                        looping = obj->IsAnimationLooping(v);
                    }
                    if (v != 0)
                    {
                        obj->SetNextAnimation(v);
                    }
                }
            }
        }
    }
}
