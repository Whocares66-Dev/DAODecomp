extern float g_lookDistanceLimitsSquared;
extern float DAT_00C35788;
extern float DAT_00C3578C;
extern float DAT_00C35790;

class CRules {
public:
    static float GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
};

class Animation {
public:
    static void InitializeLookAtThresholds(void);
};

// FUNCTION: 0x006C9E80
void __cdecl Animation::InitializeLookAtThresholds(void)
{
    g_lookDistanceLimitsSquared = 65505.0f;
    DAT_00C35788 = 65505.0f;
    DAT_00C3578C = 65505.0f;
    DAT_00C35790 = 65505.0f;
    float a = CRules::GetGlobalFloat(9, 0x3fc13de1, 0.0f);
    DAT_00C3578C = a * a;
    float b = CRules::GetGlobalFloat(10, 0x3fc13de1, 0.0f);
    DAT_00C35790 = b * b;
}
