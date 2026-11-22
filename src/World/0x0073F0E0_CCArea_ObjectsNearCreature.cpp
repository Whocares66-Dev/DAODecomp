// Candidate for 0x0073F0E0 CCArea::ObjectsNearCreature.
#include "Math/Sphere.h"
#include "CGameObject.h"
#include <new>

__forceinline Math::Sphere::Sphere() : center(0) {}
__forceinline Math::Sphere::~Sphere() {}

class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
};

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

struct ScriptKey {
    int b;
    int c;
};

struct Entry {
    CGameObject* obj;
    unsigned int flags;
};

void __cdecl _invalid_parameter_noinfo();
struct Hdr {
    int unk;
    Entry* first;
    Entry* last;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline bool empty() const { return size() == 0; }
    __forceinline Entry* data() { if (empty()) return 0; Entry* p=first; if(p>last) _invalid_parameter_noinfo(); if(p>=last) _invalid_parameter_noinfo(); return p; }
};

class CCArea {
public:
    int RoomAt(void* point);
    Hdr* SpatialQuerySphere(int unused, Math::Sphere* sphere);
    void ObjectsNearCreature(CGameObject* creature, float radius, bool filter, std::vector<CGameObject*>* out);
};

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x0073F0E0
void CCArea::ObjectsNearCreature(CGameObject* creature, float radius, bool filter, std::vector<CGameObject*>* out)
{
    __declspec(align(16)) struct Wrapper {
        // Integer backing preserves the original stack-buffer security classification;
        // a direct Sphere member's opaque char padding would introduce a GS cookie.
        int storage[sizeof(Math::Sphere) / sizeof(int)];
        __forceinline Wrapper(float* p, float r) {
            Math::Sphere* sphere = new (storage) Math::Sphere;
            sphere->center.x=p[0]; sphere->center.y=p[1]; sphere->center.z=p[2]; sphere->radius=r;
        }
        __forceinline ~Wrapper() { ((Math::Sphere*)storage)->Math::Sphere::~Sphere(); }
    } wrapper((float*)((char*)creature + 0x120), radius);

    int room = RoomAt((float*)((char*)creature + 0x120));
    if (room != 0) {
        Hdr* q = SpatialQuerySphere(room + 0x278, (Math::Sphere*)wrapper.storage);
        unsigned int count = q->size();
        Entry* base = q->data();
        for (unsigned int i = 0; i < count; ++i) {
            CGameObject* obj = base[i].obj;
            ScriptKey key;
            CGameObject* value = obj;
            key.b = 0;
            key.c = 4;
            ScriptVariableTable* sb = (ScriptVariableTable*)((char*)obj + 0x2e0);
            int v = sb->ForScript_GetLocalInt(&key.b);
            if ((!filter || ((base[i].flags & 2) > 0)) && v <= 0 && obj != 0) {
                unsigned int a = obj->CGameObject_data.Get();
                unsigned int b = creature->CGameObject_data.Get();
                if (a != b) {
                    out->push_back(value);
                }
            }
        }
    }
}
