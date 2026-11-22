// Candidate for 0x00648FC0 World::RaycastObjectIds.

#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)

void _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    bool empty();
    void push_back(const T& value);
    unsigned int size() {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T& operator[](unsigned int i) {
        return *(i < size() ? first + i : 0);
    }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

class Scene {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(std::vector<Math::CollisionOutputParameter>* out, void* from, void* to, unsigned int mask, int zero1, int zero2);
};

namespace Core {
class Vec {
public:
    template<class T> int VectorIndexOf(T* value);
};
}

class World {
public:
    static Scene* CurrentScene();
    static void __stdcall RaycastObjectIds(void* ids, void* p0, void* p1, unsigned int mask);
};

// FUNCTION: 0x00648FC0
void __stdcall World::RaycastObjectIds(void* ids, void* p0, void* p1, unsigned int mask)
{
    Scene* scene = CurrentScene();
    if (scene != 0) {
        std::vector<Math::CollisionOutputParameter> hits(0);
        scene->vf18(&hits, p0, p1, mask, 0, 0);
        if (!hits.empty()) {
            Core::Vec* set = (Core::Vec*)ids;
            for (unsigned int i = 0; i < hits.size(); ++i) {
                unsigned int id = hits[i].i28;
                if (set->VectorIndexOf<unsigned int>(&id) == -1) {
                    ((std::vector<unsigned int>*)set)->push_back(id);
                }
            }
        }
    }
}
