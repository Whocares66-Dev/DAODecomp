// The original translation unit of the object 0x00A38A40..0x00A38B60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PartyFollow.h"
#include <math.h>
#include <xmmintrin.h>
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CCArea.h"
#include "SmartData/Attribute.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "Quaternion.h"
#include "CurrentActionQueue.h"
#include "GameModeController.h"
#include "Math/Vector3.h"
#include "MovementPath.h"
#include "SubAction.h"
#include "Command.h"

int g_debugPartyFollowFormation;

static __forceinline int FollowerArea(const CCCreature &follower)
{
    return follower.areaId;
}

static __forceinline __m128 SubtractVector(__m128 left, __m128 right)
{
    return _mm_sub_ps(left, right);
}

unsigned char __cdecl IsObjectOnScreen(CCObject *object, const Math::Vector4f *offset, int marginX, int marginY);

#include "AnimClip.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Math/VectorUA4f.h"
#include <intrin.h>
#include <wchar.h>

namespace
{
__forceinline Math::Vector4f ScaleKeyVector(const Math::Vector4f &vector, float scale)
{
    return Math::Vector4f(vector.x * scale, vector.y * scale, vector.z * scale);
}

__forceinline Math::Vector4f AddKeyVectors(const Math::Vector4f &left, const Math::Vector4f &right)
{
    Math::Vector4f sum;
    sum.v = _mm_add_ps(left.v, right.v);
    return sum;
}

struct GobListPointer
{
    char *data;
    unsigned int offset;
};

__forceinline Vector3 *AsVector3(float *p)
{
    return reinterpret_cast<Vector3 *>(p);
}

} // namespace

// Note: `this` (ECX) at runtime is a 4-float formation row (e.g. s_walkFormation[slot]), not a PartyFollow instance.
// FUNCTION: 0x00A38A40
Math::Vector4f PartyFollow::SlotOffsetLocation(const Math::Vector4f &leaderPos, const Math::Vector4f &leaderDir)
{
    const float *offset = slotLength;
    Math::Vector4f result;
    Math::Vector4f *out = &result;
    out->x = leaderPos.x;
    out->y = leaderPos.y;
    out->z = leaderPos.z;
    Math::Vector4f rot;
    Math::Vector4f nrm;
    Vector3 *__restrict n;
    {
        Math::Vector4f tmp(offset[0], offset[1], offset[2]);
        n = Vector3::Normalized((Vector3 *)&nrm, reinterpret_cast<const Vector3 *>(&tmp));
    }
    Quaternion::RotateVector(
        (Vector3 *)&rot,
        &Quaternion::FromYawPitchRoll(Vector3::ToAngle(*reinterpret_cast<const Vector3 *>(&leaderDir)), 0.0f, 0.0f), n);
    {
        Math::Vector4f buf;
        buf.x = offset[0];
        buf.y = offset[1];
        buf.z = offset[2];
        float sum = buf.x * buf.x + buf.y * buf.y + buf.z * buf.z;
        float len = (float)sqrt(sum);
        __m128 o = out->v;
        buf.x = rot.x * len;
        buf.y = rot.y * len;
        buf.z = rot.z * len;
        out->v = _mm_add_ps(o, buf.v);
    }
    return result;
}

PartyFollow::~PartyFollow()
{
}

float PartyFollow::s_walkFormation[11][4] = {
    {-1.5f, -1.0f, 0.0f, 0.0f}, {1.5f, -1.0f, 0.0f, 0.0f},  {0.0f, -2.5f, 0.0f, 0.0f}, {-1.5f, -4.0f, 0.0f, 0.0f},
    {1.5f, -4.0f, 0.0f, 0.0f},  {-3.0f, -2.0f, 0.0f, 0.0f}, {3.0f, -2.0f, 0.0f, 0.0f}, {-1.0f, -3.0f, 0.0f, 0.0f},
    {1.0f, -3.0f, 0.0f, 0.0f},  {-3.5f, -1.0f, 0.0f, 0.0f}, {3.5f, -1.0f, 0.0f, 0.0f}};

float PartyFollow::s_arrivalFormation[11][4] = {
    {-1.0f, -0.5f, 0.0f, 0.0f}, {1.0f, -0.5f, 0.0f, 0.0f},  {0.0f, -1.0f, 0.0f, 0.0f}, {-2.0f, -1.0f, 0.0f, 0.0f},
    {2.0f, -1.0f, 0.0f, 0.0f},  {-3.0f, -1.0f, 0.0f, 0.0f}, {3.0f, -1.0f, 0.0f, 0.0f}, {-1.0f, -2.0f, 0.0f, 0.0f},
    {1.0f, -2.0f, 0.0f, 0.0f},  {-3.0f, -2.0f, 0.0f, 0.0f}, {3.0f, -2.0f, 0.0f, 0.0f}};

float PartyFollow::s_formationTight1[11][4] = {
    {-1.38f, -0.88f, 0.0f, 0.0f}, {1.38f, -0.88f, 0.0f, 0.0f}, {0.0f, -2.13f, 0.0f, 0.0f},
    {-1.63f, -3.25f, 0.0f, 0.0f}, {1.63f, -3.25f, 0.0f, 0.0f}, {-3.0f, -1.75f, 0.0f, 0.0f},
    {3.0f, -1.75f, 0.0f, 0.0f},   {-1.0f, -2.75f, 0.0f, 0.0f}, {1.0f, -2.75f, 0.0f, 0.0f},
    {-3.38f, -1.25f, 0.0f, 0.0f}, {3.38f, -1.25f, 0.0f, 0.0f}};

float PartyFollow::s_formationTight2[11][4] = {
    {-1.25f, -0.75f, 0.0f, 0.0f}, {1.25f, -0.75f, 0.0f, 0.0f}, {0.0f, -1.75f, 0.0f, 0.0f}, {-1.75f, -2.5f, 0.0f, 0.0f},
    {1.75f, -2.5f, 0.0f, 0.0f},   {-3.0f, -1.5f, 0.0f, 0.0f},  {3.0f, -1.5f, 0.0f, 0.0f},  {-1.0f, -2.5f, 0.0f, 0.0f},
    {1.0f, -2.5f, 0.0f, 0.0f},    {-3.25f, -1.5f, 0.0f, 0.0f}, {3.25f, -1.5f, 0.0f, 0.0f}};

float PartyFollow::s_formationTight3[11][4] = {
    {-1.13f, -0.63f, 0.0f, 0.0f}, {1.13f, -0.63f, 0.0f, 0.0f}, {0.0f, -1.38f, 0.0f, 0.0f},
    {-1.88f, -1.75f, 0.0f, 0.0f}, {1.88f, -1.75f, 0.0f, 0.0f}, {-3.0f, -1.25f, 0.0f, 0.0f},
    {3.0f, -1.25f, 0.0f, 0.0f},   {-1.0f, -2.25f, 0.0f, 0.0f}, {1.0f, -2.25f, 0.0f, 0.0f},
    {-3.13f, -1.75f, 0.0f, 0.0f}, {3.13f, -1.75f, 0.0f, 0.0f}};

// FUNCTION: 0x00A38B50
AnimClip::~AnimClip()
{
}
