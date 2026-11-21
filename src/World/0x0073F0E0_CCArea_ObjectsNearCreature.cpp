// Candidate for 0x0073F0E0 CCArea::ObjectsNearCreature.

namespace Math {
class Sphere {
public:
    __forceinline Sphere(float* p, float r) { center[0]=p[0]; center[1]=p[1]; center[2]=p[2]; radius=r; }
    virtual ~Sphere() {}
    int pad0[3];
    float center[4];
    float radius;
};
}

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk;
};
}

class CGameObject {
public:
    char pad0[4];
    SmartData::Attribute attr4;
    char pad1[0x120 - 8];
    float pos[4];
};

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
    __declspec(align(16)) struct Wrapper { Math::Sphere sphere; __forceinline Wrapper(float* p, float r) : sphere(p,r) {} } wrapper(creature->pos, radius);

    int room = RoomAt(creature->pos);
    if (room != 0) {
        Hdr* q = SpatialQuerySphere(room + 0x278, &wrapper.sphere);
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
                unsigned int a = obj->attr4.Get();
                unsigned int b = creature->attr4.Get();
                if (a != b) {
                    out->push_back(value);
                }
            }
        }
    }
}


