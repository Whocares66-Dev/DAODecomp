#include <xmmintrin.h>
#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// out of line in the exe (0x005C1770, 0x0063D330)
template<> void* ECBase::ECDynArray<unsigned int>::At(unsigned int n);
template<> void std::vector<unsigned int>::resize(size_type newSize);

struct __declspec(align(16)) Vector3 { float x,y,z; };
class Location { public: float x,y,z; int pad[5]; int area; ~Location(); __forceinline Vector3 GetPosition() const { Vector3 v={x,y,z}; return v; } __forceinline int GetArea() const { return area; } };
class CVirtualMachine { public: int StackPopObject(unsigned int*); int StackPopInteger(int*); int StackPopString(ECBase::ECString*); int StackPopEngineStructure(int,Location**); int StackPushArray(const ScriptArray*); };
class CCObject;
class CCArea { public: ECBase::ECDynArray<unsigned int> GetNearestObjects(CCObject*,int,int,ECBase::ECString*,int,int,int,int,int); ECBase::ECDynArray<unsigned int> GetNearestObjectsToLocation(Vector3*,int,int); };
class CCObject { public: CCArea* Area(); };
class CClientExoApp { public: CCObject* GetObjectById(unsigned int); CCArea* GetGameObjectById(int); };
extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int GetNearestObjects(int,int); };
// FUNCTION: 0x00671510
int ScriptCommand::GetNearestObjects(int command, int argc)
{
    unsigned int object = -1;
    ECBase::ECString text;
    int filter = -1;
    int type = 0;
    Location* location;
    ECBase::ECDynArray<unsigned int> found;
    ECBase::ECDynArray<unsigned int> result;
    Vector3 position = {0.0f, 0.0f, 0.0f};
    location = 0;

    if (command == 0x1b1 || command == 0x1b3 || command == 0x1b4 || command == 0x7f) {
        if (!g_pVirtualMachine->StackPopObject(&object)) return -639;
    } else if (command == 0x1b2) {
        if (!g_pVirtualMachine->StackPopEngineStructure(1, &location)) return -639;
    }
    if (command == 0x1b3) {
        if (!g_pVirtualMachine->StackPopString(&text)) return -639;
    } else if (command == 0x1b4) {
        if (!g_pVirtualMachine->StackPopInteger(&filter)) return -639;
    } else if (command == 0x7f) {
        if (!g_pVirtualMachine->StackPopInteger(&type)) return -639;
    }

    int flags, count;
    if (!g_pVirtualMachine->StackPopInteger(&flags)) return -639;
    if (!g_pVirtualMachine->StackPopInteger(&count)) return -639;
    if (count <= 0) count = 1;

    if (command == 0x1b1 || command == 0x1b3 || command == 0x1b4 || command == 0x7f) {
        int a = 0;
        if (!g_pVirtualMachine->StackPopInteger(&a)) return -639;
        int b = 0;
        if (!g_pVirtualMachine->StackPopInteger(&b)) return -639;
        int c = 0;
        if ((command == 0x1b1 && argc > 5) || argc > 6) {
            if (!g_pVirtualMachine->StackPopInteger(&c)) return -639;
        }
        CCObject* obj = g_clientExoApp->GetObjectById(object);
        if (obj) {
            CCArea* area = obj->Area();
            if (area)
                found = area->GetNearestObjects(obj, flags, count, &text, filter, type, a, b, c);
        }
    } else if (command == 0x1b2) {
        CClientExoApp* app = g_clientExoApp;
        Vector3 temp = location->GetPosition();
        *(__m128*)&position = *(__m128*)&temp;
        CCArea* area = app->GetGameObjectById(location->GetArea());
        if (area) found = area->GetNearestObjectsToLocation(&position, flags, count);
    }

    int size = found.size();
    int n;
    if (size < count) {
        size = found.size();
        n = size;
    } else {
        n = count;
    }
    result.resize(n);
    for (int i = 0; i < n; ++i)
        *(unsigned int*)result.At(i) = *(unsigned int*)found.At(i);

    ScriptArray* array = new ScriptArray(&result);
    if (!g_pVirtualMachine->StackPushArray(array)) return -638;
    delete array;
    if (location) {
        delete location;
        location = 0;
    }
    return 0;
}
