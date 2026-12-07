#include "PCH/WorldPCH.h"
#include "Math/MathEpsilon.h"
#include "NoWinClassMacros.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class CCCreature;

template <class T> static __forceinline typename std::vector<T>::size_type CallVectorSize(const std::vector<T> *v)
{
    __pragma(inline_depth(0)) typename std::vector<T>::size_type n = v->size();
    __pragma(inline_depth()) return n;
}

#include <math.h>
#include <new>
#include <xmmintrin.h>
#include <fvec.h>
#include "CCArea.h"
#include "Geometry.h"
#include "CCCreature.h"
#include "CCObject.h"
#include "CCPlayer.h"
#include "CCParty.h"
#include "CGameObject.h"
#include "CClientExoApp.h"
#include "MovementPath.h"
#include "Pathfinding/Path.h"
#include "MovementParameters.h"
#include "ScriptVariableTable.h"
#include "World.h"
#include "Math/Sphere.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "CWalkHitInfo.h"

void __cdecl _invalid_parameter_noinfo();
// CCAreaPathing constants in .rdata (0x00B1B7B4..0x00B1B7BF; 0x00B1B7B0 1e-6f is already in non-COMDAT .rdata).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kAreaPathingStepZLimit = 0.5f; // 0x00B1B7B4 (CCObject::RequestPath)
extern const float kAreaPathingWalkMargin = 0.5f; // 0x00B1B7B8
extern const float kAreaPathingZero = 0.0f;       // 0x00B1B7BC

extern const double DAT_00B1B7D0;
unsigned int g_randomSymmetricSeed;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

template <> inline unsigned int &ECBase::ECDynArray<unsigned int>::operator[](unsigned int n)
{
    if (n < InlineSize())
        return CheckedAt(n);
    return s_default;
}

static __forceinline int Minimum(int a, int b)
{
    return a < b ? (_ReadWriteBarrier(), a) : (_ReadWriteBarrier(), b);
}

static __forceinline int RandomRange(int low, int high)
{
    g_randomSymmetricSeed = g_randomSymmetricSeed * 0x343fd + 0x269ec3;
    int value = (int)(g_randomSymmetricSeed >> 16 & 0x7fff);
    return value % (high - low + 1) + low;
}

struct ScriptKey
{
    int b;
    int c;
};

struct SpatialHitEntry
{
    CGameObject *obj;
    unsigned int flags;
};

struct Hdr
{
    int unk;
    SpatialHitEntry *first;
    SpatialHitEntry *last;
    __forceinline unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
    __forceinline bool empty() const
    {
        return size() == 0;
    }
    __forceinline SpatialHitEntry *data()
    {
        if (empty())
            return 0;
        SpatialHitEntry *p = first;
        if (p > last)
            _invalid_parameter_noinfo();
        if (p >= last)
            _invalid_parameter_noinfo();
        return p;
    }
};

__declspec(align(16)) struct ContactVec4
{
    float x, y, z, w;
};

// FUNCTION: 0x0073D520
float CCArea::GetGroundHeight(const float *position)
{
    return GroundHeight((void *)position, (void *)0, (void *)0);
}

// FUNCTION: 0x0073D540
int RandomSymmetric(int n)
{
    g_randomSymmetricSeed = g_randomSymmetricSeed * 0x343fd + 0x269ec3;
    int r = (int)((g_randomSymmetricSeed >> 0x10) & 0x7fff);
    return r % (n * 2) - n;
}

// FUNCTION: 0x0073D570
int CCArea::CreatureContactTest(MovementPath *mover, const float *position, unsigned int id, float x, float y,
                                float radius, int distanceMode, int discMode, unsigned int *outId)
{
    if (distanceMode != 0)
    {
        ContactVec4 c;
        c.x = x;
        c.y = y;
        c.z = 0.0f;
        ContactVec4 d;
        *(__m128 *)&d = _mm_sub_ps(_mm_load_ps(position), *(__m128 *)&c);
        float dx = d.x;
        float dy = d.y;
        float dz = d.z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist > radius)
        {
        }
        else
        {
            goto yes;
        }
    }
    if (outId != 0)
    {
        *outId = id;
    }
    if (discMode == 1 && mover != 0)
    {
        unsigned int moverId = mover->targetId;
        CClientExoApp *app = g_clientExoApp;
        CCCreature *a = app->GetCreatureById(moverId);
        CCCreature *b = g_clientExoApp->GetCreatureById(id);
        if (a != 0 && b != 0)
        {
            float sumY = a->Movement()->parameters->radius;
            sumY = b->Movement()->parameters->radius + sumY;
            __m128 d = _mm_sub_ps(a->position.v, b->position.v);
            float dx = d.m128_f32[0];
            float dy = d.m128_f32[1];
            float dz = 0.0f;
            float sq = dy * dy + dx * dx + dz * dz;
            if (sq < (float)(sumY * sumY))
            {
                goto yes;
            }
        }
    }
    return 0;
yes:
    return 1;
}

// FUNCTION: 0x0073D6E0
int MovementPath::HasPathSearch()
{
    Pathfinding::Path *p = path;
    if (p != 0 && (p->hasValidSearch || p->superRoute.size() != 0))
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0073D710
void CCArea::VisitCreatures_NoOp()
{
    CCPlayer *player = g_clientExoApp->player;
    if (player == 0)
        return;
    CCParty *party = player->party;
    if (party == 0)
        return;
    ECBase::ECDynArray<unsigned int> *v = &party->activePartyIds;
    unsigned int i = 0;
    while (i < v->size())
    {
        g_clientExoApp->GetCreatureById((*v)[i]);
        ++i;
    }
}

// The callee's body in this unit (0x00451990, as in src/Core/Vector3.cpp): the
// caller folds its SSE operands and keeps the call order only when the compiler
// sees it.
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static __forceinline Math::Vector4f Sub(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f d;
    d.v = _mm_sub_ps(a.v, b.v);
    return d;
}
static __forceinline float Magnitude(const Math::Vector4f &v)
{
    return Vector3::Magnitude(*(const Vector3 *)&v);
}

// The named intermediates below are load-bearing: VC8 orders the x87 reloads
// after the first sqrt (x0, y0, x1, y1 at +0x1AE) by the function's
// local-symbol count, and only this count reproduces the exe's order (one
// scalar or pointer local more or fewer flips it; aggregate and const locals do
// not count).
// FUNCTION: 0x0073D780
bool CCArea::IsSegmentClearOfCreatures(float x0, float y0, float x1, float y1, void *mover, int limitToStartRadii,
                                       int testPushAside, void *outBlockerId, int testWalkTarget)
{
    unsigned int *blocker = static_cast<unsigned int *>(outBlockerId);
    const double epsilon = 0.0000009999999974752427;
    if (!(x1 + epsilon < x0) && x1 - epsilon <= x0 && !(y0 > y1 + epsilon) && y0 >= y1 - epsilon)
        return true;
    MovementPath *path = static_cast<MovementPath *>(mover);
    if (!path)
        return false;
    const double pad = 0.009999999776482582;
    MovementParameters *params = path->parameters;
    float moverRadius = params->radius + pad;
    unsigned moverId = params->moverId;
    CCCreature *moverCreature = g_clientExoApp->GetCreatureById(moverId);
    if (!moverCreature)
        testPushAside = 0;
    unsigned target = path->targetId;
    float dy = y1 - y0;
    float dx = x1 - x0;
    float maxx = x1 > x0 ? x1 : x0, minx = x1 < x0 ? x1 : x0;
    float maxy = y1 > y0 ? y1 : y0, miny = y1 < y0 ? y1 : y0;
    float inv = 0.0f, slope, intercept;
    if (dx == 0.0f)
    {
        slope = 0.0f;
        intercept = 0.0f;
    }
    else
    {
        slope = dy / dx;
        intercept = y0 - slope * x0;
        inv = sqrtf(1.0f / (slope * slope + 1.0f));
    }
    const float ground = 0.0f;
    Math::Vector4f start(x0, y0, ground), end(x1, y1, ground);
    const double margin = 6.0;
    int count = objectIds.InlineSize();
    int high = count - 1;
    unsigned index;
    if (FindObjectIndexByX(&index, maxx + margin))
        high = index;
    unsigned low = 0;
    if (FindObjectIndexByX(&index, minx - margin))
        low = index;
    for (; (int)low <= high; ++low)
    {
        unsigned id = objectIds[low];
        CCCreature *c = g_clientExoApp->GetCreatureById(id);
        if (c && id != moverId && id != target && !c->IsDead() && c->GetShownInRoom() && (unsigned char)c->IsActive() &&
            (!testPushAside || c->CanBePushedAside()))
        {
            MovementPath *creaturePath = c->Movement();
            MovementParameters *creatureParams = creaturePath->parameters;
            float creatureRadius = creatureParams->radius;
            float radius = creatureRadius + moverRadius;
            Math::Vector4f segment = Sub(start, end);
            float px = c->position.x, py = c->position.y;
            Math::Vector4f p(px, py, 0.0f);
            Math::Vector4f toCreature = Sub(start, p);
            float distance = Magnitude(toCreature);
            float length = Magnitude(segment);
            if (distance <= (float)(length + radius))
            {
                if (dx == 0.0f)
                {
                    if (p.y <= miny)
                    {
                        Math::Vector4f endpoint(minx, miny, 0.0f);
                        if (Magnitude(Sub(endpoint, p)) <= radius &&
                            !CreatureContactTest(path, &p.x, id, x0, y0, radius, limitToStartRadii, testWalkTarget,
                                                 blocker))
                            return false;
                    }
                    else if (p.y >= maxy)
                    {
                        Math::Vector4f endpoint(maxx, maxy, 0.0f);
                        if (Magnitude(Sub(endpoint, p)) <= radius &&
                            !CreatureContactTest(path, &p.x, id, x0, y0, radius, limitToStartRadii, testWalkTarget,
                                                 blocker))
                            return false;
                    }
                    else if (p.x >= minx - radius && p.x <= maxx + radius &&
                             !CreatureContactTest(path, &p.x, id, x0, y0, radius, limitToStartRadii, testWalkTarget,
                                                  blocker))
                        return false;
                }
                else
                {
                    double line = intercept + slope * p.x;
                    float d = inv * fabsf((float)(p.y - line));
                    if (d < radius)
                    {
                        const float one = 1.0f;
                        float sign = one;
                        if (p.y < line)
                            sign = -1.0f;
                        float q = sign * d * slope * inv + p.x;
                        float span = sqrtf(radius * radius - d * d) * inv;
                        double left = q - span;
                        if ((minx <= left || minx <= q + span) && (left <= maxx || q + span <= maxx) &&
                            !CreatureContactTest(path, &p.x, id, x0, y0, radius, limitToStartRadii, testWalkTarget,
                                                 blocker))
                            return false;
                    }
                }
            }
        }
    }
    if (blocker)
        *blocker = 0xffffffff;
    return true;
}

// FUNCTION: 0x0073DE20
float CCArea::GetGridHeightAt(void *position)
{
    Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
    int areaId = CGameObject_data.Get();
    return world->GetCellHeight(areaId, position);
}

// FUNCTION: 0x0073DE50
float CCArea::GetGridCellSize()
{
    Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
    int areaId = CGameObject_data.Get();
    return world->GetCellSize(areaId);
}

// FUNCTION: 0x0073DE70
int CCArea::IsLocationSafe(Math::Vector4f *param_1, MovementPath *param_2, bool param_3)
{
    int areaId = CGameObject_data.Get();
    if (param_2->IsFree(param_1, areaId, 0, 0))
    {
        float r = param_2->parameters->radius;
        Math::Vector4f hi;
        Math::Vector4f lo;
        hi.x = -r;
        hi.y = -r;
        hi.z = 0.0f;
        lo.v = _mm_add_ps(param_1->v, hi.v);
        hi.x = r;
        hi.y = r;
        hi.z = r + r;
        hi.v = _mm_add_ps(param_1->v, hi.v);
        if (IsSegmentClearExceptMover(&lo, &hi, param_2, false))
        {
            if (!param_3 || IsSegmentClearOfCreatures(lo.x, lo.y, hi.x, hi.y, param_2, 0, 0, 0, 0))
                return 1;
        }
    }
    return 0;
}

static __forceinline void RotateAboutUnitZ(Math::Vector4f &out, const Vector3f &v, float angle)
{
    Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(&out), reinterpret_cast<const Vector3 *>(&v),
                             reinterpret_cast<const Vector3 *>(&Vector3f::UnitZ()), angle);
}

// FUNCTION: 0x0073DF70
bool CCArea::FanSearch(const Math::Vector4f *start, const Vector3 *direction, float maxDistance, MovementPath *path,
                       Math::Vector4f *result)
{
    if (!path)
    {
        _ReadBarrier();
        return false;
    }

    float radialStep = GetGridCellSize() * 0.5;
    float zero = 0.0f;
    if (radialStep <= zero)
    {
        result->v = start->v;
        _ReadBarrier();
        return false;
    }

    Vector3f forward = Vector3::Normalized(Vector3f(direction->x, direction->y, zero));
    float initialRadius = maxDistance >= radialStep ? radialStep : maxDistance;
    float y = start->y;
    float x = start->x;
    float z = GetGridHeightAt((void *)start);
    Math::Vector4f origin;
    origin.x = x;
    origin.y = y;
    origin.z = z;

    float radius = initialRadius;
    double limit = maxDistance;
    if (!(radius <= maxDistance))
    {
        _ReadBarrier();
        return false;
    }

    const double stepNumerator = radialStep * 360.0;
    const double degreesToRadians = 0.017453279346227646;
    for (;;)
    {
        int rawStep = (int)(stepNumerator / (radius * 8.0));
        int angularStep = 5 > Minimum(120, rawStep) ? 5 : Minimum(120, rawStep);
        int jitter = RandomRange(-45, 14);
        int angle = 0;
        do
        {
            float offset = (float)jitter;
            Math::Vector4f rotated;
            RotateAboutUnitZ(rotated, forward, (double)angle * degreesToRadians + offset);
            Math::Vector4f delta;
            delta.x = radius * rotated.x;
            delta.y = rotated.y * radius;
            delta.z = radius * rotated.z;
            Math::Vector4f point;
            point.v = _mm_add_ps(origin.v, delta.v);
            if (IsLocationSafe(&point, path, false))
            {
                point.z = GetGridHeightAt(&point);
                if (IsSegmentClearExceptMover(&origin, &point, path, true))
                {
                    point.z = GroundHeight(&point, 0, 0);
                    result->v = point.v;
                    return true;
                }
            }
            if (angle > 5)
            {
                Math::Vector4f opposite;
                RotateAboutUnitZ(opposite, forward, offset - (double)angle * degreesToRadians);
                Math::Vector4f otherDelta;
                otherDelta.x = radius * opposite.x;
                otherDelta.y = radius * opposite.y;
                otherDelta.z = radius * opposite.z;
                Math::Vector4f otherPoint;
                otherPoint.v = _mm_add_ps(otherDelta.v, origin.v);
                if (IsLocationSafe(&otherPoint, path, false))
                {
                    otherPoint.z = GetGridHeightAt(&otherPoint);
                    if (IsSegmentClearExceptMover(&origin, &otherPoint, path, true))
                    {
                        otherPoint.z = GroundHeight(&otherPoint, 0, 0);
                        result->v = otherPoint.v;
                        return true;
                    }
                }
            }
            angle += angularStep;
        } while (angle < 180);
        radius += radialStep;
        if (!(radius <= limit))
        {
            _ReadWriteBarrier();
            return false;
        }
    }
}

// FUNCTION: 0x0073E370
int CCArea::GetSafeLocation(const Math::Vector4f *position, float maxRadius, MovementPath *path, int reachable,
                            Math::Vector4f *out, bool snap, int creatureCheck, float minRadius)
{
    union {
        int raw;
        bool flag;
    } checkArg;
    checkArg.raw = creatureCheck;
    bool &check = checkArg.flag;
    Math::Vector4f p;
    float cell, ring;
    if (!path || !out)
        return 0;
    p.x = position->x;
    p.y = position->y;
    p.z = position->z;
    if (snap)
        p.z = GetGroundHeight(&p.x);
    if (minRadius == 0.0f && IsLocationSafe(&p, path, check))
    {
        out->v = p.v;
        return 1;
    }
    if (reachable)
    {
        World *world = static_cast<World *>(g_clientExoApp->world);
        if (world)
        {
            float rr = path->parameters->radius > DAT_00B1B7D0 ? 0.15f : path->parameters->radius;
            World::HitResult hit;
            Math::Vector4f offs;
            offs.x = 0.0f;
            offs.y = 0.0f;
            offs.z = (float)(rr + 0.5 + 9.999999974752427e-07);
            Math::Vector4f c;
            c.v = _mm_add_ps(offs.v, p.v);
            if (world->OverlapSphereNearest(&hit, &c, rr, 0x2011124))
            {
                out->v = p.v;
                return 0;
            }
        }
    }
    cell = (float)(GetGridCellSize() * 0.5);
    if (cell <= 0.0f)
    {
        out->v = p.v;
        return 0;
    }
    ring = minRadius <= 0.0f ? cell : minRadius;
    double radiusLimit = maxRadius;
    while (ring <= radiusLimit)
    {
        float x0 = position->x - ring;
        float x1 = position->x + ring;
        float y0 = position->y - ring;
        float y1 = ring + position->y;
        float x = x0;
        double limit = x1;
        if (x <= limit)
        {
            do
            {
                p.x = x;
                p.y = y0;
                p.z = GetGridHeightAt(&p);
                if (IsLocationSafe(&p, path, check) &&
                    (!reachable || IsSegmentClearExceptMover((void *)position, &p, path, true)))
                {
                    p.z = GroundHeight(&p, 0, 0);
                    out->v = p.v;
                    return 1;
                }
                p.x = x;
                p.y = y1;
                p.z = GetGridHeightAt(&p);
                if (IsLocationSafe(&p, path, check) &&
                    (!reachable || IsSegmentClearExceptMover((void *)position, &p, path, true)))
                {
                    p.z = GroundHeight(&p, 0, 0);
                    out->v = p.v;
                    return 1;
                }
                x = cell + x;
            } while (x <= limit);
        }
        float y = y0 + cell;
        limit = y1 - cell;
        if (y <= limit)
        {
            do
            {
                p.x = x0;
                p.y = y;
                p.z = GetGridHeightAt(&p);
                if (IsLocationSafe(&p, path, check) &&
                    (!reachable || IsSegmentClearExceptMover((void *)position, &p, path, true)))
                {
                    p.z = GroundHeight(&p, 0, 0);
                    out->v = p.v;
                    return 1;
                }
                p.x = x1;
                p.y = y;
                p.z = GetGridHeightAt(&p);
                if (IsLocationSafe(&p, path, check) &&
                    (!reachable || IsSegmentClearExceptMover((void *)position, &p, path, true)))
                {
                    p.z = GroundHeight(&p, 0, 0);
                    out->v = p.v;
                    return 1;
                }
                y = cell + y;
            } while (y <= limit);
        }
        ring = ring + cell;
    }
    return 0;
}

// FUNCTION: 0x0073E7F0
int CCArea::NearestFree(const Math::Vector4f *pos, const Math::Vector4f *dir, float radius, MovementPath *path,
                        int reachable, Math::Vector4f *out)
{
    struct
    {
        Math::Vector4f *volatile destination;
        float distance;
    } search;
    search.destination = out;
    if (path == 0 || out == 0)
    {
        return 0;
    }
    Math::Vector4f candidate;
    candidate.x = dir->x;
    candidate.y = dir->y;
    candidate.z = 0.0f;
    Math::Vector4f heading;
    Vector3::Normalized(&heading, &candidate);
    float halfCell = GetGridCellSize() * 0.5;
    Math::Vector4f delta;
    delta.x = halfCell * heading.x;
    delta.y = halfCell * heading.y;
    delta.z = halfCell * heading.z;
    candidate.v = _mm_add_ps(pos->v, delta.v);
    candidate.z = GetGroundHeight(&candidate.x);
    if (IsLocationSafe(&candidate, path, false) == 1)
    {
        search.destination->v = candidate.v;
        return 1;
    }
    if (halfCell <= 0.0f)
    {
        search.destination->v = candidate.v;
        return 0;
    }
    {
        Math::Vector4f lateral;
        lateral.y = -heading.x;
        search.distance = halfCell;
        const double limit = radius;
        if (limit >= search.distance)
        {
            do
            {
                struct
                {
                    float forwardZ;
                    float forwardX;
                } row;
                int halfWidth = (int)((search.distance + 0.01) / halfCell);
                int index = -halfWidth;
                if (index <= halfWidth)
                {
                    row.forwardX = static_cast<volatile float &>(heading.x) * search.distance;
                    float forwardY = static_cast<volatile float &>(heading.y) * search.distance;
                    row.forwardZ = heading.z * search.distance;
                    do
                    {
                        F32vec4 origin(pos->v);
                        float offset = (float)index;
                        Math::Vector4f side;
                        side.x = static_cast<volatile float &>(heading.y) * offset;
                        side.y = static_cast<volatile float &>(lateral.y) * offset;
                        side.z = offset * 0.0f;
                        Math::Vector4f forward;
                        forward.x = row.forwardX;
                        forward.y = forwardY;
                        forward.z = row.forwardZ;
                        candidate.v = (origin += F32vec4(forward.v)) + F32vec4(side.v);
                        candidate.z = GetGridHeightAt(&candidate);
                        if (IsLocationSafe(&candidate, path, false) == 1)
                        {
                            candidate.z = GroundHeight(&candidate, 0, 0);
                            search.destination->v = candidate.v;
                            return 1;
                        }
                    } while (++index <= halfWidth);
                }
                search.distance = search.distance + halfCell;
            } while (search.distance <= limit);
        }
        return GetSafeLocation(pos, static_cast<volatile float &>(radius), path, reachable, search.destination, true, 0,
                               0.0f);
    }
}

static __forceinline Math::Vector4f Subtract(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f t = a;
    t.v = _mm_sub_ps(a.v, b.v);
    return t;
}
static __forceinline Math::Vector4f FromXYZ(float x, float y, float z)
{
    Math::Vector4f t;
    t.x = x;
    t.y = y;
    t.z = z;
    return t;
}
static __forceinline float InitScale(int &level, int value)
{
    level = value;
    return 1.0f;
}
static __forceinline const ::Vector3 *AsVector3(const Math::Vector4f &v)
{
    return (const ::Vector3 *)&v;
}
struct MoverAccess
{
    Pathfinding::World *w;
    __forceinline void SetMoverClass(bool v)
    {
        w->pathfinder.flag0C0 = v;
    }
    __forceinline void SetMoverSize(float v)
    {
        w->pathfinder.moverSize = v;
    }
};
float g_requestPathStepScale = 1.0f;

// FUNCTION: 0x0073EA80
int CCObject::RequestPath(CCCreature *creature, const Math::Vector4f *target, const Math::Vector4f *overrideStart)
{
    int area = CGameObject_data.Get();
    if (!creature)
        return 8;
    MovementPath *path = creature->Movement();
    if (!path)
        return 8;
    unsigned char found = (unsigned char &)path->found;
    if (found == 1)
        return found;
    MoverAccess world = {g_clientExoApp->pathfindingWorld};
    world.SetMoverClass(creature->ghost != 0);
    world.SetMoverSize(creature->PersonalSpace());
    Pathfinding::Vector4f start(0.0f, 0.0f, 0.0f), goal(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f);
    if ((char)path->HasPathSearch())
    {
        Math::Vector4f temp;
        temp.x = path->startPosition.x;
        temp.y = path->startPosition.y;
        temp.z = path->startPosition.z;
        start = temp;
        temp.x = path->goalPosition.x;
        temp.y = path->goalPosition.y;
        temp.z = path->goalPosition.z;
        goal = temp;
        temp.x = path->goalDirection.x;
        temp.y = path->goalDirection.y;
        temp.z = path->goalDirection.z;
        direction = temp;
    }
    else
    {
        start = creature->position;
        if (overrideStart)
            start = *overrideStart;
        goal = *target;
        Math::Vector4f unit;
        direction = *(Math::Vector4f *)::Vector3::Normalized((::Vector3 *)&unit, AsVector3(Subtract(goal, start)));
        CCArea *a = (CCArea *)this;
        int currentArea = CGameObject_data.Get();
        if (!path->IsFree((void *)target, currentArea, 0, 0))
        {
            Math::Vector4f neg = FromXYZ(-direction.x, -direction.y, -direction.z);
            a->NearestFree(target, &neg, 2.0f, path, 0, &goal);
        }
        currentArea = CGameObject_data.Get();
        if (!path->IsFree(&start, currentArea, 0, 0))
        {
            if (a->FanSearch(&start, (::Vector3 *)&direction, 5.0f, path, &start))
                path->startsAwayFromMover = true;
            else if (a->NearestFree(&start, &direction, 5.0f, path, 0, &start))
                creature->SetPosition(&start, false);
        }
        path->SetStart(area, start, creature->orientation);
        path->SetGoal(area, &goal, &direction);
    }
    path->LiftObstacle();
    CCCreature *other = g_clientExoApp->GetCreatureById(path->targetId);
    if (other)
        other->Movement()->LiftObstacle();
    int result;
    if (path->Direct(0, 0))
    {
        const Math::Vector4f *__restrict facing = &creature->orientation;
        path->Clear();
        path->SetStart(area, start, *facing);
        path->SetGoal(area, &goal, &direction);
        path->AddWaypoint(*(::Vector3 *)&start);
        path->AddWaypoint(*(::Vector3 *)&goal);
        result = 1;
    }
    else
    {
        int level;
        float scale = InitScale(level, creature->aiLevel);
        if (level > 3)
        {
            double factor = (float)(level - 3) + 1.0;
            if (factor > 2.0)
                factor = 2.0;
            scale = (float)factor;
        }
        scale = g_requestPathStepScale * scale;
        result = path->Step((float)(scale * 0.003000000026077032));
        if (result != 1 && result != 2 && result != 4 && result != 3 && result != 6 && result != 7 &&
            fabs(start.z - goal.z) <= kAreaPathingStepZLimit)
        {
            CWalkHitInfo hit;
            float radius = path->parameters->radius;
            bool canWalk =
                ((CCArea *)this)
                    ->WalkLine(*(::Vector3 *)&start, *(::Vector3 *)&goal, radius, kAreaPathingStepZLimit, &hit) == 1;
            if (canWalk)
            {
                path->Clear();
                path->SetStart(area, start, creature->orientation);
                path->SetGoal(area, &goal, &direction);
                path->AddWaypoint(*(::Vector3 *)&start);
                path->AddWaypoint(*(::Vector3 *)&goal);
                result = 1;
            }
            else
                result = 5;
        }
    }
    creature->PlaceObstacle();
    unsigned targetId = path->targetId;
    other = g_clientExoApp->GetCreatureById(targetId);
    if (other)
        other->PlaceObstacle();
    if (result == 1)
        path->SetFound(true, 0);
    else if (result == 5)
        path->SetFailed(true, 0);
    return result;
}

// FUNCTION: 0x0073EFE0
int CCArea::GetAreasOfEffectAffecting(const Math::Vector4f &position, ECBase::ECDynArray<unsigned int> &outIds)
{
    int result = 0;
    for (unsigned int i = 0; i < triggerAndAreaOfEffectIds.InlineSize(); i += 1)
    {
        if (!outIds.VectorContains(triggerAndAreaOfEffectIds[i]))
        {
            CCObject *obj = g_clientExoApp->GetObjectById(triggerAndAreaOfEffectIds[i]);
            if (obj != 0)
            {
                if (obj->ContainsPoint(&position.x) != 0)
                {
                    result = 1;
                    outIds.push_back(triggerAndAreaOfEffectIds[i]);
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x0073F0E0
void CCArea::ObjectsNearCreature(CGameObject *creature, float radius, bool filter, std::vector<CGameObject *> *out)
{
    __declspec(align(16)) struct Wrapper
    {
        int storage[sizeof(Math::Sphere) / sizeof(int)];
        __forceinline Wrapper(const Math::Vector4f &p, float r)
        {
            Math::Sphere *sphere = new (storage) Math::Sphere(p);
            sphere->radius = r;
        }
        __forceinline ~Wrapper()
        {
            ((Math::Sphere *)storage)->Math::Sphere::~Sphere();
        }
    } wrapper(static_cast<CCObject *>(creature)->position, radius);

    int room = RoomAt((float *)((char *)creature + 0x120));
    if (room != 0)
    {
        Hdr *q = (Hdr *)(SpatialQuerySphere(room + 0x278, (Math::Sphere *)wrapper.storage));
        unsigned int count = q->size();
        SpatialHitEntry *base = q->data();
        for (unsigned int i = 0; i < count; ++i)
        {
            CGameObject *obj = base[i].obj;
            ScriptKey key;
            CGameObject *value = obj;
            key.b = 0;
            key.c = 4;
            ScriptVariableTable *sb = (ScriptVariableTable *)((char *)obj + 0x2e0);
            int v = sb->ForScript_GetLocalInt((const ScriptVariableKey *)(&key.b));
            if ((!filter || ((base[i].flags & 2) > 0)) && v <= 0 && obj != 0)
            {
                unsigned int a = obj->CGameObject_data.Get();
                unsigned int b = creature->CGameObject_data.Get();
                if (a != b)
                {
                    out->push_back(value);
                }
            }
        }
    }
}

static __forceinline Math::Vector4f FromSimd(__m128 v)
{
    Math::Vector4f r;
    r.v = v;
    return r;
}
static __forceinline Math::Vector4f Add(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return FromSimd(_mm_add_ps(_mm_load_ps(&a.x), b.v));
}
static __forceinline float Dot(const volatile Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
static __forceinline float LengthSquared2D(const Math::Vector4f &a)
{
    float zero = 0.0f;
    return a.x * a.x + a.y * a.y + zero * zero;
}

static __forceinline Math::Vector4f *SetEndpoint(Math::Vector4f &dst, const Math::Vector4f &src)
{
    dst.v = src.v;
    return &dst;
}
// Construct the normalized return value directly in its aligned direction slot.
struct DirectionWorkspace
{
    Math::Vector4f dir;
    Math::Vector4f difference;
};
// FUNCTION: 0x0073F230
void CCArea::CreaturesInTheWay(CCCreature *creature, const Math::Vector4f *pos, bool filter,
                               ECBase::ECDynArray<CCCreature *> *out)
{
    DirectionWorkspace heading;
    Math::Vector4f &dir = heading.dir;
    Math::Vector4f &difference = heading.difference;
    difference.v = _mm_sub_ps(pos->v, creature->position.v);
    Vector3::Normalized(&dir, &difference);
    float radius = creature->Movement()->parameters->radius;
    difference.y = -dir.x;
    float lateralX = dir.y * radius;
    Math::Vector4f side(lateralX, difference.y * radius, 0.0f * radius);
    ObjectsNearCreature(creature, (float)(creature->PersonalSpace() + 1.0), filter, (std::vector<CGameObject *> *)out);
    Math::Vector4f end = Add(*pos, Math::Vector4f(dir.x * radius, lateralX, dir.z * radius));
    float otherRadius;
    unsigned i = 0;
    if (i < CallVectorSize(out))
    {
        do
        {
            CCCreature *other = (*out)[i];
            if (!other)
                continue;
            const Math::Vector4f *center = &other->position;
            __m128 start = _mm_load_ps(&creature->position.x);
            Math::Vector4f delta = FromSimd(_mm_sub_ps(center->v, start));
            otherRadius = other->Movement()->parameters->radius;
            if (Dot(delta, dir) >= 0.0f)
            {
                Math::Vector4f a(0.0f, 0.0f, 0.0f), b(0.0f, 0.0f, 0.0f);
                int count =
                    Geometry::SegmentSphereIntersections(center, otherRadius, &creature->position, &end, &a, &b, 0);
                if (radius > static_cast<double>(0.2f))
                {
                    if (count > 0)
                        continue;
                    struct
                    {
                        Math::Vector4f leftEnd, rightEnd, leftStart, rightStart;
                    } edges;
                    if (Geometry::SegmentSphereIntersections(
                            center, otherRadius, SetEndpoint(edges.leftStart, Add(creature->position, side)),
                            SetEndpoint(edges.leftEnd, Add(side, end)), &a, &b, 0) > 0)
                        continue;
                    count = Geometry::SegmentSphereIntersections(
                        center, otherRadius, SetEndpoint(edges.rightStart, Sub(creature->position, side)),
                        SetEndpoint(edges.rightEnd, Sub(end, side)), &a, &b, 0);
                }
                if (count > 0)
                    continue;
            }
            float radiusSquared = otherRadius * otherRadius;
            Math::Vector4f fromStart = FromSimd(_mm_sub_ps(center->v, _mm_load_ps(&creature->position.x)));
            difference.v = _mm_sub_ps(center->v, pos->v);
            if (radiusSquared < LengthSquared2D(fromStart) && radiusSquared < LengthSquared2D(difference))
            {
                out->RemoveValue(other);
                --i;
            }
        } while (++i < CallVectorSize(out));
    }
}
