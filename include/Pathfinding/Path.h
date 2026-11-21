#pragma once
#include <windows.h>
void __cdecl operator_delete(void*) throw();
struct Vector3 { float x,y,z; static void* Zero(); };
namespace Math { struct Vector4f { float x,y,z,w; Vector4f():x(0),y(0),z(0) {} }; }
namespace ECBase {
template<class T> struct ECDynArray {
 int unk0; T* first; T* last; int end;
 int Count() { if (!first) return 0; return ((int)last-(int)first)/12; }
 void* At(unsigned int); void RemoveAt(int); void RemoveRange(int,int); void InsertAt(float*,int);
};
}
namespace std { template<class T> struct vector {
 int unk0; T* first; T* last; T* end;
 vector(unsigned int); void push_back(const T&); void _Tidy(bool); void _Tidy() throw(); ~vector() { _Tidy(); }
}; }
namespace Pathfinding {
struct Vector3 { float x,y,z; };
class PathFollower { public: int unk0,unk4; float moverRadius,unkC; int fineExpansions; std::vector<float> list14; std::vector<void*> list24; void Reset(); ~PathFollower(); PathFollower(); };
class PathBase { public:
 char pad0[8];
 struct Route { unsigned int *first,*last,*end; ~Route() throw() { if(first) operator_delete(first); first=0; last=0; end=0; } };
 Route superRoute; char pad1[4]; Route firstLevelRoute; char pad2[0x70-0x24];
 PathBase(); ~PathBase() {}
};
class Path : public PathBase { public:
 std::vector<Vector3> waypoints; void* waypointExtra; Math::Vector4f* barredPosition; int nextIndex; unsigned char farGoal,wide;
 int GetPointCount(); void* GetWaypoint(int); void SetWaypoint(float*,int); Math::Vector4f* GetBarredPosition(); void RemoveWaypoint(int); void RemoveWaypoints(int,int); Path(); ~Path(); void AddWaypoint(const Vector3&); void InsertWaypoint(float*,int); void SetWaypointAndTruncate(float*,int); void ClearWaypoints(); void Free();
}; }


