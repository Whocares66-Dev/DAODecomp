#include "NoWinClassMacros.h"
#include <math.h>
#include <xmmintrin.h>
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "MovementPath.h"
#include "MovementParameters.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"

// The callee's body in this unit (0x00451990, as in src/Core/Vector3.cpp): the
// caller folds its SSE operands and keeps the call order only when the compiler
// sees it.
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

__forceinline Math::Vector4f Sub(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f d;
    d.v = _mm_sub_ps(a.v, b.v);
    return d;
}
__forceinline float Magnitude(const Math::Vector4f &v)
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
    int count = objectIds.size();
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
