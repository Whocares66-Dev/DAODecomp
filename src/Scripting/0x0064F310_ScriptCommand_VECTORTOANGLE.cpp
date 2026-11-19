#include <windows.h>
#include <xmmintrin.h>

struct __declspec(align(16)) Vector3 {
    float x;
    float y;
    float z;
    float w;
    static Vector3* Normalized(Vector3* out, const Vector3* in);
    static float ToAngle(const Vector3& v);
};

class CVirtualMachine {
public:
    int StackPopVector(float* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int VECTORTOANGLE(int, int);
};

// FUNCTION: 0x0064F310
int ScriptCommand::VECTORTOANGLE(int, int)
{
    Vector3 v;
    Vector3 n;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float*)&v) == 0)
        return -639;
    Vector3* p = Vector3::Normalized(&n, &v);
    *(__m128*)&v = *(__m128*)p;
    float angle = Vector3::ToAngle(v);
    if (g_pVirtualMachine->StackPushFloat(angle) != 0)
        return 0;
    return -638;
}
