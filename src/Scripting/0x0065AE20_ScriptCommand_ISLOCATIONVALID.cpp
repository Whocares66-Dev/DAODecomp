#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) class Vector3 {
public:
    float x;
    float y;
    float z;
    float w;
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vector3& operator=(const Vector3& o) { *(__m128*)this = *(const __m128*)&o; return *this; }
    bool IsZero() const {
        float zero = 0.0f;
        return x == zero && y == zero && z == zero;
    }
    static float Magnitude(const Vector3& v);
};

class Stub {
public:
    void NoOp();
};

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    unsigned GetAreaById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISLOCATIONVALID(int, int);
};

struct Location {
    float x, y, z, w;
    float ox, oy, oz, ow;
    unsigned int areaId;
    Vector3 GetPosition() const { return Vector3(x, y, z); }
    Vector3 GetOrientation() const { return Vector3(ox, oy, oz); }
};

// FUNCTION: 0x0065AE20
int ScriptCommand::ISLOCATIONVALID(int, int)
{
    Location* local = 0;
    unsigned result = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&local) == 0)
        return -639;
    if (local != 0) {
        unsigned areaId = local->areaId;
        result = 1;
        if (g_clientExoApp->GetAreaById(areaId) == 0)
            result = 0;
        Vector3 a;
        a = local->GetPosition();
        {
            Vector3 b;
            b = local->GetOrientation();
            if (a.IsZero() && Vector3::Magnitude(b) == 0.0f)
                result = 0;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(result) == 0)
        return -638;
    if (local != 0) {
        Stub* p = (Stub*)local;
        p->NoOp();
        ECMemory::operator_delete(p);
    }
    return 0;
}
