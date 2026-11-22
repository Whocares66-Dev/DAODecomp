#include <xmmintrin.h>
namespace std {
class wstring { public: wchar_t pad[14]; wstring(); ~wstring(); };
template<class T> class vector;
template<> class vector<void*> { public: int pad; void** begin; void** end; void** capacity; vector(unsigned int); ~vector() throw() { _Tidy(); } void _Tidy() throw(); };
template<> class vector<unsigned int> : public vector<void*> { public: void resize(unsigned int); };
template<> class vector<int> { public: int pad; int* begin; int* end; int* capacity; vector(unsigned int); ~vector() throw() { ((vector<void*>*)this)->_Tidy(); } void resize(unsigned int n) { ((vector<unsigned int>*)this)->resize(n); } };
}
#include "ScriptArray.h"
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> { public: ECDynArray(unsigned n):std::vector<T>(n) {} ECDynArray& operator=(const ECDynArray&); };
}
namespace Core {
// A four-byte aggregate index stays on the stack under VC8 fastcall.
// The array pointer arrives in ECX; the callee returns with ret 4.
struct VectorIndex { unsigned int value; };
template<class T> void* __fastcall VectorAt(ECBase::ECDynArray<T>*, VectorIndex);
}
struct __declspec(align(16)) Vector3 { float x,y,z; };
class Location { public: float x,y,z; int pad[5]; int area; ~Location(); __forceinline Vector3 GetPosition() const { Vector3 v={x,y,z}; return v; } __forceinline int GetArea() const { return area; } };
class CVirtualMachine { public: int StackPopObject(unsigned int*); int StackPopInteger(int*); int StackPopString(std::wstring*); int StackPopEngineStructure(int,Location**); int StackPushArray(ScriptArray*); };
class CCObject;
class CCArea { public: ECBase::ECDynArray<int> GetNearestObjects(CCObject*,int,int,std::wstring*,int,int,int,int,int); ECBase::ECDynArray<int> GetNearestObjectsToLocation(Vector3*,int,int); };
class CCObject { public: CCArea* Area(); };
class CClientExoApp { public: CCObject* GetObjectById(unsigned int); CCArea* GetGameObjectById(int); };
extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int GetNearestObjects(int,int); };
// FUNCTION: 0x00671510
int ScriptCommand::GetNearestObjects(int command, int argc)
{
    unsigned int object = -1;
    std::wstring text;
    int filter = -1;
    int type = 0;
    Location* location;
    ECBase::ECDynArray<int> found(0);
    ECBase::ECDynArray<int> result(0);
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

    int size = found.begin == 0 ? 0 : (int)(found.end - found.begin);
    int n;
    if (size < count) {
        size = found.begin == 0 ? 0 : (int)(found.end - found.begin);
        n = size;
    } else {
        n = count;
    }
    result.resize(n);
    for (int i = 0; i < n; ++i) {
        Core::VectorIndex index = {i};
        *(int*)Core::VectorAt(&result, index) = *(int*)Core::VectorAt(&found, index);
    }

    ScriptArray* array = new ScriptArray(&result);
    if (!g_pVirtualMachine->StackPushArray(array)) return -638;
    delete array;
    if (location) {
        delete location;
        location = 0;
    }
    return 0;
}
