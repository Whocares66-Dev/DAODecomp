#include "CCArea.h"
#include "RoomMask.h"
#include "CCCreature.h"
#include "CRoom.h"
#include "KDCreatureBranch.h"
#include "KDCreatureNode.h"

template<> void std::vector<CreatureTreeEntry>::push_back(const CreatureTreeEntry& value);

// FUNCTION: 0x00685B50
int CCArea::SpatialQueryNode(IKDNode* node, std::vector<CreatureTreeEntry>* result, RoomMask* roomMask, const Math::Vector4f* center, float radius2)
{
    union { CreatureTreeEntry e; int axis; };
    if (node->vf04() == 0) {
        ((KDCreatureNode*)node)->GetEntry((unsigned int*)&e);
        CCCreature* obj = (CCCreature*)e.unk0[0];
        _ReadWriteBarrier();
        if (obj != 0) {
            CRoom* room = obj->room;
            if (!(e.unk0[1] & 1) && (e.unk0[1] & 4) && room != 0 &&
                roomMask->Intersects((unsigned __int64*)&room->masks)) {
                float d = Math::Vector4f::DistanceSquared(&obj->position, center);
                unk5E4++;
                if (d <= radius2) {
                    result->push_back(e);
                    return 1;
                }
                return 0;
            }
            unk5EC++;
        }
        return 0;
    }
    KDCreatureBranch* br = (KDCreatureBranch*)node;
    RoomMask* const mask = roomMask;
    if (reinterpret_cast<RoomMask*>(br->roomMask)->IntersectsRoomMask(mask)) {
        axis = 1;
        float split = 0.0f;
        br->GetSplit(&axis, &split);
        float diff;
        if (axis == 0) diff = split - center->x;
        else diff = split - center->y;
        unk5E0++;
        float d2 = diff * diff;
        int r;
        if (diff >= 0.0f) {
            r = SpatialQueryNode(static_cast<IKDNode*>(br->left), result, mask, center, radius2);
            if (d2 <= radius2) {
                unk5E0++;
                node = static_cast<IKDNode*>(br->right);
                RoomMask* farMask = static_cast<RoomMask* volatile&>(roomMask);
                r += SpatialQueryNode(node, result, farMask, center, radius2);
            }
        } else {
            r = SpatialQueryNode(static_cast<IKDNode*>(br->right), result, mask, center, radius2);
            if (d2 <= radius2) {
                unk5E0++;
                node = static_cast<IKDNode*>(br->left);
                RoomMask* farMask = static_cast<RoomMask* volatile&>(roomMask);
                r += SpatialQueryNode(node, result, farMask, center, radius2);
            }
        }
        return r;
    }
    unk5F0++;
    return 0;
}
