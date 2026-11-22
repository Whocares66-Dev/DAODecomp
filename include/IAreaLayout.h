#pragma once
#include "Resources.h"
#include "AtmosphereConstants.h"
#include <new>

class IAreaLayout;
class IRoomLayout {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(IAreaLayout*, int);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual bool vf74();
    char unk4[0x10];
    int roomId; // +0x14
};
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

#ifdef DAO_ADOPT_AREA_LOAD_TYPES
namespace std {
template<> class vector<Math::CollisionOutputParameter> {
    typedef Math::CollisionOutputParameter T;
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
namespace std { __forceinline Math::CollisionOutputParameter& vector<Math::CollisionOutputParameter>::operator[](unsigned i) { if(i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } return g_collisionOutputParameter; } }

#else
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

#endif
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


namespace Math {
class Vector4f { public: float x,y,z,w; Vector4f():x(0),y(0),z(0),w(1){} ~Vector4f() {} static Vector4f& GetOrigin() { static Vector4f s_vector; return s_vector; } };
}
namespace Core {
class PointerArray { public: IRoomLayout** items; unsigned count; void Free() throw(); void DeleteAll(); ~PointerArray() throw(); };
}
namespace ECBase { template<class T> struct ECStaticArray { static T s_default; }; }
template<class T> class FixedArray {
public:
    IRoomLayout** items; unsigned count;
    FixedArray(unsigned); __forceinline ~FixedArray() throw() { ((Core::PointerArray*)this)->Free(); }
    IRoomLayout** GetItems();
    __forceinline unsigned size() const { return count; }
    __forceinline IRoomLayout*& operator[](unsigned i) { if(i >= count) return ECBase::ECStaticArray<IRoomLayout*>::s_default; return items[i]; }
    __forceinline IRoomLayout** operator+(unsigned i) { return items+i; }
    __forceinline void DeleteAll() { ((Core::PointerArray*)this)->DeleteAll(); }
};
namespace std {
template<class T> class _Tree { public: int unk0; void* head; int size, unkC, unk10; void* _Buynode(); _Tree() { head=_Buynode(); ((char*)head)[0x15]=1; ((void**)head)[1]=head; ((void**)head)[0]=head; ((void**)head)[2]=head; size=0; unk10=0; } void* erase(void*,void*,void*,void*,void*);
~_Tree() { int it[2]; void* first=*(void**)head; erase(it,this,first,this,head); void* node=head; operator delete(node); head=0; size=0; } };
}
namespace EC { struct RoomBounds { float a,b,c,d,e,f; std::wstring s; RoomBounds():a(0),b(0),c(0),d(0),e(0),f(0),s(L""){} }; class RoomBoundsMap { public: char data[0x44]; RoomBoundsMap(RoomBounds); ~RoomBoundsMap(); }; }
#pragma pack(push,4)
class IAreaLayout {
public:
    IAreaLayout();
    virtual ~IAreaLayout();
    virtual int GetRoomCount();
    virtual void* RoomAt(Graphics::ISceneInstance*, Math::Vec3*);
    virtual IRoomLayout* GetRoomAtIndex(int);
    virtual void* GetRoomById(int);
    virtual void* GetLayoutChunk();
    virtual bool Load(void*,int);
    virtual void Clear();
    void UnloadRooms();
    int CountPendingRooms();
    void* FindRoomById(int);
 std::wstring s10,s2c; char pad48[8]; float f50,f54,f58,f5c,f60,f64,f68; char pad6c[8]; volatile unsigned char b74; char pad75[3]; volatile int i78,i7c; union { std::wstring* arr80; volatile int i80; }; volatile int i84; char pad88[8]; volatile float f90,f94,f98,f9c; volatile int ia0,ia4; float fa8; volatile float fac,fb0; Math::Vector4f sunlightColor,sunlightCharacterColor; char padd4[12]; volatile float fe0; float fe4; float fe8; float fec; unsigned char bf0; char padf1[15]; float f100,f104,f108,f10c,f110,f114,f118; char pad11c[4]; AtmosphereConstants liveAtm,areaAtm; Resources res420; FixedArray<unsigned> rooms; std::wstring s42c; std::_Tree<int> map448; EC::RoomBoundsMap rbm45c; void* p4a0; int p4a4;
};
#pragma pack(pop)
