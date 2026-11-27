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

unsigned char __cdecl IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);

// FUNCTION: 0x00760460
void PartyFollow::SetCatchUp(CCCreature* leader, CCCreature* follower)
{
    CCCombatData* combatData = follower->combatData;
    if (combatData == 0 || combatData->combatState == 0) {
        Math::Vector4f d;
        d.v = _mm_sub_ps(leader->position.v, follower->position.v);
        float sum = d.y * d.y + d.x * d.x + d.z * d.z;
        float dist = (float)sqrt(sum);
        if (dist > 2.0f) {
            if (IsObjectOnScreen(follower, 0, 0, 0) == 0) {
                float t = (float)((double)dist - 2.0);
                follower->movementController.speedOffset = (float)((double)t / 2.5);
            }
        }
    }
}

// FUNCTION: 0x00760520
float PartyFollow::GetSlotLength(int slot)
{
    float result = 5.0f;
    if (slot < 11) {
        float* p = s_walkFormation[slot];
        Math::Vector4f pos;
        pos.x = p[0];
        pos.y = p[1];
        pos.z = p[2];
        Math::Vector4f zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        Math::Vector4f d;
        *(__m128*)&d = _mm_sub_ps(*(__m128*)&zero, *(__m128*)&pos);
        float sum = d.x * d.x + d.y * d.y + zero.z * zero.z;
        float len = (float)sqrt(sum);
        result = len;
    }
    return result;
}

// FUNCTION: 0x007607F0
PartyFollow::PartyFollow()
{
    for (unsigned int slot = 0; slot < 11; ++slot)
        slotLength[slot] = GetSlotLength(slot);
}

// FUNCTION: 0x00760810
float* PartyFollow::WouldBeLocation(float* out, void* followerObject, void* leaderObject, unsigned int slot, int arrival)
{
    CCCreature* follower = static_cast<CCCreature*>(followerObject);
    CCCreature* leader = static_cast<CCCreature*>(leaderObject);
    out[0] = leader->position.x;
    out[1] = leader->position.y;
    out[2] = leader->position.z;
    if (slot <= 10) {
        Math::Vector4f dir;
        Math::Vector4f pos;
        *(__m128*)&dir = leader->movementController.movementDirection.v;
        pos.x = leader->position.x;
        pos.y = leader->position.y;
        pos.z = leader->position.z;
        float sum = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
        float len = (float)sqrt(sum);
        static const double s_minUnitDirectionLength = 0.99;
        if (len < s_minUnitDirectionLength) {
            *(__m128*)&dir = leader->orientation.v;
        }
        unsigned int objectId = leader->CGameObject_data.Get();
        PartyFollow::SlotLocation(objectId, (float*)&pos, (float*)&dir, slot, follower, follower->GetArea(), out, arrival);
        return out;
    }
    leader->GetArea()->GetSafeLocation((const Math::Vector4f *)(out), 4.0f, follower->Movement(), 1, (Math::Vector4f *)(out), false, 1, 0.0f);
    return out;
}

// FUNCTION: 0x00760940
bool PartyFollow::LeaderPerceives(CCCreature* leader, CCCreature* follower)
{
    if (leader != 0 && follower != 0) {
        int key = follower->CGameObject_data.Get();
        if (!leader->perceivedIds.Contains(&key))
            return false;
    }
    return true;
}

// FUNCTION: 0x00760C60
void PartyFollow::ResetCatchUp(CCParty* party)
{
    ECBase::ECDynArray<unsigned int> a(0);
    a = party->activePartyIds;
    ECBase::ECDynArray<unsigned int> b(0);
    b = party->nonPartyFollowerIds;

    unsigned n = a.size();
    unsigned total = n + b.size();
    for (unsigned i = 0; i < total; ++i) {
        CCCreature* c;
        if (i < n) c = g_clientExoApp->GetCreatureById(a[i]);
        else c = g_clientExoApp->GetCreatureById(b[i-n]);
        if (c) c->movementController.speedOffset = 0.0f;
    }
}

// FUNCTION: 0x00A38A40
Math::Vector4f PartyFollow::SlotOffsetLocation(const Math::Vector4f& leaderPos, const Math::Vector4f& leaderDir)
{
    Math::Vector4f result;
    Math::Vector4f* out = &result;
    out->x = leaderPos.x;
    out->y = leaderPos.y;
    out->z = leaderPos.z;
    Math::Vector4f rot;
    Math::Vector4f nrm;
    Math::Vector4f buf;
    buf.x = slotLength[0];
    buf.y = slotLength[1];
    buf.z = slotLength[2];
    Quaternion::RotateVector((Vector3*)&rot, Quaternion::FromYawPitchRoll((Quaternion*)&buf, Vector3::ToAngle(*reinterpret_cast<const Vector3*>(&leaderDir)), 0.0f, 0.0f), Vector3::Normalized((Vector3*)&nrm, (Vector3*)&buf));
    buf.x = slotLength[0];
    buf.y = slotLength[1];
    buf.z = slotLength[2];
    float sum = buf.x * buf.x + buf.y * buf.y + buf.z * buf.z;
    float len = (float)sqrt(sum);
    __m128 o = *reinterpret_cast<__m128*>(out);
    buf.x = rot.x * len;
    buf.y = rot.y * len;
    buf.z = rot.z * len;
    *reinterpret_cast<__m128*>(out) = _mm_add_ps(o, *reinterpret_cast<__m128*>(&buf));
    return result;
}
