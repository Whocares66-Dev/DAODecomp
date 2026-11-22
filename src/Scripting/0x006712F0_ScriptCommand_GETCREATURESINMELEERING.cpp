

#include <ScriptArray.h>

// MeleeRings.h declares a second std::vector template. Keep its object-vector
// layout and the MeleeRings declaration used by this handler together here.
namespace std {
template<> class vector<int> {
public:
    void* _Myfirstiter;
    int* first;
    int* last;
    int* end;

    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }

    __forceinline unsigned int size() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void RemoveAt(unsigned int index);
};
}

struct Vector3 {
    float x, y, z;
    static const Vector3& UnitY();
    static float SignedAngleBetween(const Vector3& a, const Vector3& b);
};

class MeleeRing;
class MeleeRings {
public:
    std::vector<MeleeRing*> rings;
    void GetBodiesInArc(void* out, float start, float end, unsigned int ringIndex);
};

class Core {
public:
    template<class T> T* VectorAt(unsigned int index);
};

class GroupHostility {
public:
    int ForScript_IsObjectHostile(unsigned int a, unsigned int b);
};

class CCCreature {
public:
    char pad0[0x130];
    Vector3 facing;
    char pad13C[0xa08];
    MeleeRings meleeRings;
};

class CClientExoApp {
public:
    char pad0[0x1b0];
    GroupHostility* groupHostility;
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopFloat(float* out);
    int StackPopInteger(int* out);
    int StackPushArray(int* arr);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCREATURESINMELEERING(int, int);
};

// FUNCTION: 0x006712F0
int ScriptCommand::GETCREATURESINMELEERING(int, int argc)
{
    unsigned int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    float start = 0.0f;
    float end = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&start) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&end) == 0)
        return -639;
    int hostileOnly = 0;
    if (g_pVirtualMachine->StackPopInteger(&hostileOnly) == 0)
        return -639;
    int ringIndex = 0;
    if (argc > 4) {
        if (g_pVirtualMachine->StackPopInteger(&ringIndex) == 0)
            return -639;
    }
    std::vector<int> bodies(0);
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0) {
        float angle = Vector3::SignedAngleBetween(creature->facing, Vector3::UnitY());
        start = angle + start;
        end = angle + end;
        MeleeRings* rings = &creature->meleeRings;
        rings->GetBodiesInArc(&bodies, start, end, ringIndex);
        if (hostileOnly == 1) {
            unsigned int index = 0;
            while (index < bodies.size()) {
                GroupHostility* hostility = g_clientExoApp->groupHostility;
                if (hostility->ForScript_IsObjectHostile(objectId,
                        *reinterpret_cast<Core*>(&bodies)->VectorAt<unsigned int>(index)) == 0)
                    reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(&bodies)->RemoveAt(index);
                else
                    ++index;
            }
        }
    }
    ScriptArray result(&bodies);
    if (g_pVirtualMachine->StackPushArray(&result.tag) == 0)
        return -638;
    return 0;
}
