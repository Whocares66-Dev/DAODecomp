extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Math {
struct CollisionOutputParameter {
    virtual ~CollisionOutputParameter();
    virtual void Reset();
    int pad0[7];
    unsigned flags0 : 2;
    unsigned flag : 1;
    unsigned flagsRest : 29;
    int pad1[4];
    int id34;
    int pad2[2];
    __forceinline int GetId() const { return id34; }
    __forceinline bool IsFlag() const { return flag ? true : false; }
};
struct Vec3 {
    float x, y, z;
};
struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count);
    ~vector();
    void _Tidy();
    __forceinline T& operator[](unsigned i);
    __forceinline unsigned size() const { if (first == 0) return 0; return last - first; }
};
}

extern Math::CollisionOutputParameter g_collisionOutputParameter;
namespace std { template<class T> __forceinline T& vector<T>::operator[](unsigned i) { if(i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } return g_collisionOutputParameter; } }

namespace Physics {
class IPhysicsScene {
public:
 virtual ~IPhysicsScene();
 virtual void CreatePhysicsObject();
 virtual void CreateTrigger();
 virtual void CreateController();
 virtual void RaycastClosestSegment();
 virtual void RaycastClosestSegmentMasked();
 virtual void RaycastAllSegment();
 virtual void RaycastClosestRay();
 virtual void RaycastAllRay(void* out, void* from, void* dir, int mask, int arg5);
};
}

namespace Graphics {
class ISceneInstance {
public:
    Physics::IPhysicsScene* GetPhysicsScene(int unused);
};
}

class IAreaLayout {
public:
    virtual ~IAreaLayout();
    virtual unsigned int GetRoomCount();
    virtual void* RoomAt(Graphics::ISceneInstance* scene, Math::Vec3* point);
    virtual void* GetRoomAtIndex(int index);
    virtual void* GetRoomById(int id);
    virtual void* GetLayoutChunk();
    virtual bool Load(void* name, int arg2);
    virtual void Clear();
};

// FUNCTION: 0x005D1E00
void* IAreaLayout::RoomAt(Graphics::ISceneInstance* scene, Math::Vec3* point)
{
    void* room = 0;
    if (scene != 0) {
        Physics::IPhysicsScene* ps = scene->GetPhysicsScene(0);
        if (ps != 0) {
            float tz = point->z;
            float ty = point->y;
            Math::Vec4 origin;
            origin.x = point->x;
            origin.y = ty;
            origin.z = tz + 2.0;
            Math::Vec4 dir;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = -1.0f;
            std::vector<Math::CollisionOutputParameter> results(0);
            ps->RaycastAllRay(&results, &origin, &dir, 0x20, 0);
            if (results.size() != 0) {
                for (unsigned i = 0; i < results.size(); ++i) {
                    int id = results[i].GetId();
                    if (id != -1) {
                        if (!results[i].IsFlag()) {
                            room = GetRoomById(id);
                            if (room) return room;
                        }
                    }
                }
            }
        }
    }
    return GetLayoutChunk();
}
