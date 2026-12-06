#include "PCH/WorldPCH.h"
#include "ECBase/ECDynArray.h"
#include "Math/CollisionOutputParameter.h"

extern Math::CollisionOutputParameter g_collisionOutputParameter;

// FUNCTION: 0x005CFC70 std::vector<Math::CollisionOutputParameter>::operator[]
template <> Math::CollisionOutputParameter &std::vector<Math::CollisionOutputParameter>::operator[](size_type index)
{
    ECBase::ECDynArray<Math::CollisionOutputParameter> *self =
        static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter> *>(this);
    if (index < self->InlineSize())
        return self->CheckedAt(index);
    return g_collisionOutputParameter;
}

extern __declspec(selectany) Math::CollisionOutputParameter &(
    std::vector<Math::CollisionOutputParameter>::*const g_emit_CollisionOutputParameter_Index)(
    std::vector<Math::CollisionOutputParameter>::size_type) = &std::vector<Math::CollisionOutputParameter>::operator[];
