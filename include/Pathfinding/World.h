#pragma once
#include <new>
#include <xmmintrin.h>
#include <math.h>

#include <map>

namespace Pathfinding {
struct AreaGridBounds { unsigned int v0, v1, v2, v3; };
struct AreaGridKey {
    unsigned int v[3];
    ~AreaGridKey() {}
};
class AreaGridEntry {
public:
    AreaGridEntry(AreaGridBounds bounds, bool loadAbstraction, void* extra);
    ~AreaGridEntry();
    int unk0;
    int unk4;
    int unk8;
};
}

template<class K, class V>
class Map : public std::map<K, V> {
public:
    void* FindValue(K* key);
    K defaultKey;
    V defaultValue;
};

namespace Pathfinding {
class AreaGridMap : public Map<int, AreaGridEntry*> {
public:
    AreaGridMap();
    ~AreaGridMap();
    void Clear();
    int Find(int key);
    int RemoveAreaGrid(int key);
    bool AddAreaGrid(unsigned int areaId, unsigned int s0, AreaGridBounds bounds, unsigned int extra);
    void FUN_00A486B0(int* key);
    void FUN_00842950(AreaGridKey* out, int* key);
};
}

#include <EC/ITimer.h>
struct __declspec(align(16)) Vec4 { float x,y,z,w; };
struct Quat4 { float x,y,z,w; };
class Vector3 {
public:
    float x, y, z;
    static void* UnitY();
    static float ToAngle(const Vector3&);
    static float SignedAngleBetween(void*, void*);
};
class Quaternion { public:
 static float* FromTo(float*, void*, void*);
 static Vec4* FromTo(Vec4*, void*, void*);
 static void RotateVector(float*, float*, float*);
 static void RotateVector(Vec4*, Quat4*, Vec4*);
};
namespace Pathfinding {
class PathFollower { public: int unk0, unk4; float moverRadius; };
class Path { public: int pad0[0x80/4]; PathFollower* waypointExtra; };
class Pathfinder {
public:
 __forceinline void BeginStep(EC::ITimer* clock, float limit) { timer = clock; timeLimit = limit; unkD4 = 0.0f; }
 Pathfinder(); ~Pathfinder();
 int Step(void*, void*, Path**);
 bool CanWalkStraight(const float*, const float*, char, char);
 bool CanWalkStraight(void*, void*, char, char);
 char pad0[0xc4]; float moverSize; int unkC8; EC::ITimer* timer; float timeLimit; float unkD4; void* areaGrid;
};
class Grid {
public:
 static float s_infinityClear;
 char pad0[0x20]; union { int columns; int unk20; }; union { int rows; int unk24; }; char pad1[8]; float cellSize;
 int RowOfPoint(float*); int ColumnOfPoint(float*);
 int RowOfPoint(Vec4*); int ColumnOfPoint(Vec4*);
 unsigned char CellSoundData(int,int); int GetLightSubset(int,int);
 float* CellCentreXY(float*,int,int); unsigned char CellKind(int,int);
 void AddRingCounter(int,int); void RemoveRingCounter(int,int); int CellRingCounter(int,int); void SetCellKind(int,int,unsigned char);
 void AddPlaceableCounter(int,int); void RemovePlaceableCounter(int,int); int CellCounter(int,int); float CellHeight(int,int);
 float* CellPosition(float*,int,int,bool,void*); Vec4* CellPosition(Vec4*,int,int,bool,void*);
};
}
namespace Pathfinding {
class World {
public:
    World();
    ~World();
    static World* s_instance;
    static World* CreateInstance();
    static void DestroyInstance();
    bool AddAreaGrid(unsigned int areaId, unsigned int arg2, AreaGridBounds bounds, unsigned int arg7);
    int RemoveAreaGrid(int a0);
    bool CanWalkStraight(void* location, void* goal, int flagA, int flagB);
    bool CanWalkStraightInArea(int areaId, void* from, void* to, int flagA, int flagB);
    int StepPath(void* start, void* goal, unsigned int params, Path** pathPtr, float timeLimit);
    float GetClearance(int* areaId);
    bool GetCellData(void* location, void* soundOut, void* lightSubsetOut);
    int GetStampRecordSize(int areaId, float radius);
    float GetCellSize(int areaId);
    void StampCreature(bool lift, void* position, float radius, bool ghost, bool soft, void* record);
    void StampPatch(int a1, unsigned int areaId, void* position, void* facing, Grid* extra, int mode);
    void StampPlaceablePatch(int a1, int areaId, void* position, void* orientation, void* patch, int mode);
    bool CircleClear(int areaId, void* position, float radius, bool flagA, bool flagB);
    bool TriangleClear(int areaId, float* p0, void* p1, void* p2);
    float GetCellHeight(int areaId, void* position);
    int StepPath(void* start, void* goal, unsigned int params, void** pathPtr, float timeLimit);
    int Step(void* start, void* goal, unsigned int params, void** pathPtr, float timeLimit);
    union { AreaGridMap* areaGrids; AreaGridMap* p; };  // +0x0 own, 6 files; also: ? areaGrids (own, 10 files), ? p (own, 1 files), ? f0 (own, 1 files)
    Pathfinder pathfinder;  // +0x4 own, 6 files [width from tsv]; also: float f4 (own, 1 files), Pathfinding::Pathfinder pathfinder (structs.csv, 1 files); overlapped by weaker: ECBase::ECString name0 +0xB0, float f8 +0x8, float f10 +0x10
    EC::ITimer* timer;  // +0xE0 decided (dev/member-type-decisions.tsv); also: ? timer (used, 17 files)
};
}
