#include <vector>
// Candidate for 0x0054BBC0 GraphicsStructures::Object::GetUsePointCount.
// Supply the missing nonvirtual member declaration while retaining Object's layout.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); unsigned GetUsePointCount()
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor

namespace GraphicsStructures {
struct UsePointFields {
    int pad30[(0x50 - 0x30) / 4];
    ObjectNode* rootNode;
    int pad54[(0xc8 - 0x54) / 4];
    ObjectNodeStorage::Array<unsigned> usePointNodes;
    char padD8[2];
    bool usePointsBuilt;
};

struct ChildIterator {
    ObjectNodeStorage::Array<ObjectNode*>* owner;
    ObjectNode** position;

    ChildIterator(ObjectNode** p, ObjectNodeStorage::Array<ObjectNode*>* v)
    {
        if (!v || v->first > p || p > v->last)
            _invalid_parameter_noinfo();
        owner = v;
        position = p;
    }

    ChildIterator& operator+=(int offset)
    {
        if (!owner)
            _invalid_parameter_noinfo();
        if (position + offset > owner->last || position + offset < owner->first)
            _invalid_parameter_noinfo();
        position += offset;
        return *this;
    }

    ChildIterator operator-(int offset) const
    {
        ChildIterator result = *this;
        return result += -offset;
    }

    ObjectNode*& operator*() const
    {
        if (!owner)
            _invalid_parameter_noinfo();
        if (position >= owner->last)
            _invalid_parameter_noinfo();
        return *position;
    }
};

static __forceinline ObjectNode** ChildrenBegin(ObjectNodeStorage::Array<ObjectNode*>& children)
{
    if (children.size()) return &*ChildIterator(children.first, &children);
    return 0;
}

static __forceinline ObjectNode** ChildrenEnd(ObjectNodeStorage::Array<ObjectNode*>& children)
{
    return children.size() ? &*(ChildIterator(children.last, &children) - 1) + 1 : 0;
}
}

// FUNCTION: 0x0054BBC0
unsigned int GraphicsStructures::Object::GetUsePointCount()
{
    UsePointFields& fields = *reinterpret_cast<UsePointFields*>(pad30);
    if (!fields.usePointsBuilt) {
        for (ObjectNode** it = ChildrenBegin(fields.rootNode->children); it != ChildrenEnd(fields.rootNode->children); ++it) {
            if ((*it)->GetKind() == 0xf)
                fields.usePointNodes.push_back(*reinterpret_cast<unsigned*>(it));
        }
        fields.usePointsBuilt = true;
    }
    return fields.usePointNodes.size();
}




