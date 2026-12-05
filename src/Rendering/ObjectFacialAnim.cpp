#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Core/ListQueue.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationPlayer.h"

template <>
inline __declspec(noinline) void std::list<GraphicsStructures::ObjectNode *>::push_back(
    GraphicsStructures::ObjectNode *const &_Val)
{
    _Insert(end(), _Val);
}

template <> __forceinline void std::list<GraphicsStructures::ObjectNode *>::_Tidy()
{
    clear();
    this->_Alnod.deallocate(this->_Myhead, 1);
    this->_Myhead = 0;
}

template <> __forceinline std::list<GraphicsStructures::ObjectNode *>::~list()
{
    _Tidy();
}

template <> __forceinline ECBase::ECList<GraphicsStructures::ObjectNode *>::~ECList()
{
}

#pragma inline_depth(0)
static __forceinline void ClearObjectNodeQueue(Core::ListQueue<GraphicsStructures::ObjectNode *> &q)
{
    q.clear();
}
#pragma inline_depth()

static __forceinline bool BindFacialBone(FacialAnimation::FacialAnimationPlayer *player,
                                         GraphicsStructures::ObjectNode *node, int level)
{
    FacialAnimation::IFaceAnimatableNode *faceNode = node;
    return player->BindBone(node->GetName(), faceNode, level);
}

// FUNCTION: 0x0054BCC0
bool GraphicsStructures::Object::SetFacialAnimationPlayer(FacialAnimation::FacialAnimationPlayer *player)
{
    if (facialAnimationPlayer)
    {
        facialAnimationPlayer->UnbindBones();
        FacialAnimation::FacialAnimationManager::Get()->DestroyPlayer(facialAnimationPlayer);
    }
    facialAnimationPlayer = player;

    ObjectNode *poseRoot = FindRootNodeByName(reinterpret_cast<const ECBase::ECString *>(player->GetString_BC()));
    player->SetPoseStore(static_cast<FacialAnimation::IFaceAnimatableNode *>(poseRoot));

    Core::ListQueue<ObjectNode *> queue(0);
    ObjectNode *neck = FindRootNodeByName(static_cast<const ECBase::ECString *>(GetNeckNodeName()));
    if (!neck)
        return false;

    for (ObjectNode **it = neck->children.Begin(); it != neck->children.End(); ++it)
        queue.push_back(*it);

    bool result = false;
    ObjectNode *head = 0;
    ObjectNode *node = queue.PopFront();
    while (node)
    {
        result |= BindFacialBone(player, node, 0);
        for (ObjectNode **it = node->children.Begin(); it != node->children.End(); ++it)
        {
            if (!head && *static_cast<ECBase::ECString *>((*it)->GetName()) ==
                             *static_cast<const ECBase::ECString *>(GetHeadBaseNodeName()))
                head = *it;
            else
                queue.push_back(*it);
        }
        node = queue.PopFront();
    }

    ObjectNode *mouth = 0;
    if (head)
    {
        ClearObjectNodeQueue(queue);
        queue.push_back(head);
        while ((node = queue.PopFront()) != 0)
        {
            result |= BindFacialBone(player, node, 1);
            for (ObjectNode **it = node->children.Begin(); it != node->children.End(); ++it)
            {
                if (!mouth && *static_cast<ECBase::ECString *>((*it)->GetName()) ==
                                  *static_cast<const ECBase::ECString *>(GetMouthBaseNodeName()))
                    mouth = *it;
                else
                    queue.push_back(*it);
            }
        }
        if (mouth)
        {
            ClearObjectNodeQueue(queue);
            queue.push_back(mouth);
            while ((node = queue.PopFront()) != 0)
            {
                result |= BindFacialBone(player, node, 2);
                for (ObjectNode **it = node->children.Begin(); it != node->children.End(); ++it)
                    queue.push_back(*it);
            }
        }
    }
    return result;
}
