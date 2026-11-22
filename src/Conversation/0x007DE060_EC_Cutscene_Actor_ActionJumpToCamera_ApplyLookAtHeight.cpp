#include <xmmintrin.h>

class CutscenePlayer;

namespace ECBase {
class ECString {
public:
    int pad[7];
};
}

namespace std {
template<class T> class vector {
public:
    unsigned int size() const;
    int pad0;
    T* volatile first;
    T* last;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) const {
        T* begin = first;
        unsigned count = begin ? (unsigned)(last - begin) : 0;
        if (i < count) return first[i];
        return s_default;
    }
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    float GetHeight();
    class Action {
    public:
        virtual ~Action();
        float start;
        char pad8[8];
        Actor* actor;
        char pad14[0x28 - 0x14];
        float GetGroundDelta(void* placePosition);
    };
    class ActionJumpToCamera : public Action {
    public:
        void ApplyLookAtHeight(ECBase::ECString& primaryPlace, ECBase::ECDynArray<ECBase::ECString>& secondaryPlaces, int* lookingAtType);
        char pad28[0x50 - 0x28];
        float field_0x50;
        float field_0x54;
        float field_0x58;
        float field_0x5C;
    };
    char pad0[0x150];
    CutscenePlayer* player;
};
}
}

class CutscenePlayer {
public:
    EC::Cutscene::Actor* FindActorJumpedToPlaceAt(const ECBase::ECString& tag, float time);
};

struct Vec4 {
    float x, y, z, w;
};

// FUNCTION: 0x007DE060
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtHeight(ECBase::ECString& primaryPlace, ECBase::ECDynArray<ECBase::ECString>& secondaryPlaces, int* lookingAtType)
{
    float total = 0.0f;
    unsigned int count = 0;
    Actor* primaryActor = actor->player->FindActorJumpedToPlaceAt(primaryPlace, start);
    if (primaryActor != 0) {
        total = (float)((double)this->GetGroundDelta(&primaryPlace) + 0.0);
        if (*lookingAtType == 1) {
            total = (float)((double)primaryActor->GetHeight() - 1.75 + total);
        }
        count = 1;
    }
    for (unsigned i = 0; i < secondaryPlaces.size(); ++i) {
        ActionJumpToCamera* action = this;
        Actor* found = action->actor->player->FindActorJumpedToPlaceAt(secondaryPlaces[i], action->start);
        if (found != 0) {
            total = action->GetGroundDelta(&secondaryPlaces[i]) + total;
            if (*lookingAtType == 1) {
                total = (float)((double)found->GetHeight() - 1.75 + total);
            }
            count = count + 1;
        }
    }
    float avg = total;
    if (count > 0) {
        avg = total / (float)(unsigned int)count;
    }
    __declspec(align(16)) Vec4 delta;
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = avg;
    ActionJumpToCamera* action = this;
    *(__m128*)&action->field_0x50 = _mm_add_ps(*(__m128*)&action->field_0x50, *(__m128*)&delta);
}
