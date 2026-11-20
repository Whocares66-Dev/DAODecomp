#include <windows.h>

class CCArea;
class CClientExoApp;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    CCArea* GetControlledArea();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

struct Vector {
    float x, y, z;
    Vector& operator=(const Vector& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Atmosphere {
    Vector color0;      // +0x00
    int pad0C[7];
    Vector color28;     // +0x28
    int pad34[13];
    Vector color68;     // +0x68
    int pad74[4];
    volatile int dirty; // +0x84
};

class ChunkManager {
public:
    char pad0[0x120];
    Atmosphere liveAtmosphere;
};

class CCArea {
public:
    char pad0[0x658];
    ChunkManager* chunkManager;
};

class ScriptCommand {
public:
    int SETATMOSPHERE_RGB(int, int);
};

// FUNCTION: 0x00664D60
int ScriptCommand::SETATMOSPHERE_RGB(int, int)
{
    int type;
    Vector color;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&color.x) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&color.y) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&color.z) == 0)
        return -639;
    CCArea* area = g_clientExoApp->GetParty()->GetControlledArea();
    if (area != 0) {
        Atmosphere* atmo = &area->chunkManager->liveAtmosphere;
        switch (type) {
        case 0x14:
            atmo->color28 = color;
            break;
        case 0x15:
            atmo->color68 = color;
            break;
        case 0x17:
            atmo->color0 = color;
            break;
        default:
            return -640;
        }
        atmo->dirty = 1;
    }
    return 0;
}
