// FUNCTION: 0x008111E0
class Quaternion {
public:
    static void* __cdecl Slerp(void* out, void* a, void* b, float t);
    static void* __cdecl Multiply(void* out, void* a, void* b);
};

class Animation {
public:
    static void __stdcall ComposeAdditiveRotation(void* dest, void* quat, float weight);
};

void __stdcall Animation::ComposeAdditiveRotation(void* dest, void* quat, float weight)
{
    float local_20[4];
    float local_10[4];
    local_20[0] = 0.0f;
    local_20[1] = 0.0f;
    local_20[2] = 0.0f;
    local_20[3] = 1.0f;
    float* p = (float*)Quaternion::Slerp(local_10, local_20, quat, weight);
    local_20[0] = p[0];
    local_20[1] = p[1];
    local_20[2] = p[2];
    local_20[3] = p[3];
    float* r = (float*)Quaternion::Multiply(local_10, local_20, dest);
    float* d = (float*)dest;
    d[0] = r[0];
    d[1] = r[1];
    d[2] = r[2];
    d[3] = r[3];
}
