void __cdecl operator delete(void*) throw();
#pragma once
// Some includers rename vector while including reconstructed headers.
#pragma push_macro("vector")
#undef vector
#include "Pathfinding/PathBase.h"
#include "Pathfinding/PathFollower.h"
#include <windows.h>
struct Vector3 { float x,y,z; static void* Zero(); };
namespace Math { struct Vector4f { float x,y,z,w; Vector4f():x(0),y(0),z(0) {} }; }
namespace ECBase {
template<class T> struct ECDynArray {
 int unk0; T* first; T* last; int end;
 int Count() { if (!first) return 0; return ((int)last-(int)first)/12; }
 void* At(unsigned int); void RemoveAt(int); void RemoveRange(int,int); void InsertAt(float*,int);
};
}
namespace Pathfinding { struct Vector3 { float x,y,z; }; }
namespace std { template<> class vector<Pathfinding::Vector3> {
public:
 int unk0; Pathfinding::Vector3* first; Pathfinding::Vector3* last; Pathfinding::Vector3* end;
 vector(unsigned int); void push_back(const Pathfinding::Vector3&); void _Tidy(bool); void _Tidy() throw(); ~vector() { _Tidy(); }
}; }
namespace Pathfinding {
inline PathBase::~PathBase() {}
class Path : public PathBase { public:
 char pad_006C[4];
 std::vector<Vector3> waypoints; void* waypointExtra; Math::Vector4f* barredPosition; int nextIndex; unsigned char farGoal,wide;
 int GetPointCount(); void* GetWaypoint(int); void SetWaypoint(float*,int); Math::Vector4f* GetBarredPosition(); void RemoveWaypoint(int); void RemoveWaypoints(int,int); Path(); ~Path(); void AddWaypoint(const Vector3&); void InsertWaypoint(float*,int); void SetWaypointAndTruncate(float*,int); void ClearWaypoints(); void Free();
}; }

#pragma pop_macro("vector")
