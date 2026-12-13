#pragma once
#include <new>
#include <xmmintrin.h>
#include <math.h>

#include <map>

#include "Pathfinding/AreaGridMap.h"
#include "Pathfinding/Path.h"
#include "Pathfinding/Grid.h"
#include "Math/Vector3.h"
#include <EC/ITimer.h>
#include "Quaternion.h"
#include "Pathfinding/Pathfinder.h"
struct Location;
namespace Pathfinding
{
struct PathEnd;

class World
{
  public:
    World();
    ~World();
    static World *CreateInstance();
    static void DestroyInstance();
    bool AddAreaGrid(unsigned int areaId, unsigned int gridFlags, Gff4::StructReader reader, const wchar_t *name);
    bool RemoveAreaGrid(int a0);
    bool CanWalkStraight(const PathEnd &start, const PathEnd &goal, int flagA, int flagB);
    bool CanWalkStraightInArea(int areaId, const Math::Vector4f &from, const Math::Vector4f &to, int flagA, int flagB);
    int StepPath(const PathEnd &start, const PathEnd &goal, unsigned int params, Path **pathPtr, float timeLimit);
    float GetClearance(int *areaId);
    bool GetCellData(const ::Location &location, unsigned char *soundOut, int *lightSubsetOut);
    // The call in CCCreature::OnPositionChanged 0x006B5EF0 is a noalias call (the
    // other callers are not). Both overloads fold to 0x00A46870.
    __declspec(noalias) bool GetCellData(::Location *location, unsigned char *soundOut, int *lightSubsetOut);
    int GetStampRecordSize(int areaId, float radius);
    float GetCellSize(int areaId);
    void StampCreature(bool lift, const PathEnd &stamp, float radius, unsigned char ghost, unsigned char soft,
                       unsigned char *record);
    void StampPatch(int objectId, unsigned int areaId, Math::Vector4f *position, const Math::Vector4f *orientation,
                    Grid *patch, int mode);
    void StampPlaceablePatch(int objectId, int areaId, Math::Vector4f *position, const Math::Vector4f *orientation,
                             Grid *patch, int mode);
    bool CircleClear(int areaId, const Math::Vector4f *position, float radius, unsigned char flagA,
                     unsigned char flagB);
    bool TriangleClear(int areaId, Math::Vector4f *p0, Math::Vector4f *p1, Math::Vector4f *p2);
    float GetCellHeight(int areaId, const Math::Vector4f &position);
    int Step(const PathEnd &start, const PathEnd &goal, unsigned int params, Path **pathPtr, float timeLimit);
    AreaGridMap *areaGrids; // +0x0
    Pathfinder pathfinder;  // +0x4
    EC::ITimer *timer;      // +0xE0

  private:
    struct SingletonStorage;
    static SingletonStorage *s_instance;
};
} // namespace Pathfinding
