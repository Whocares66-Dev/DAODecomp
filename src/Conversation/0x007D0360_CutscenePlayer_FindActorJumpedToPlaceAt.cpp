extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned size() const {
        if (!first) return 0;
        return last - first;
    }

    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString&);
};

template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline T& operator[](unsigned i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace EC { namespace Cutscene {
class Actor {
public:
    class Action {
    public:
        int unk0;
        float start;
        float stop;
        unsigned char type;
        char pad[0x28 - 0xd];
    };

    char pad[0x518];
    ECBase::ECDynArray<Action*> actions;
};
}}

class CutscenePlayer {
public:
    char pad[0x1c8];
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;

    EC::Cutscene::Actor* FindActorJumpedToPlaceAt(const ECBase::ECString& tag, float time);
};

// FUNCTION: 0x007D0360
EC::Cutscene::Actor* CutscenePlayer::FindActorJumpedToPlaceAt(const ECBase::ECString& tag, float time)
{
    float best = 0.0f;
    EC::Cutscene::Actor* result = 0;
    for (unsigned i = 0; i < actors.size(); ++i) {
        EC::Cutscene::Actor* actor = actors[i];
        if (actor) {
            for (unsigned j = 0; j < actor->actions.size(); ++j) {
                EC::Cutscene::Actor::Action* action = actor->actions[j];
                if (action->type == 0x19 &&
                    ((ECBase::ECString*)(action + 1))->operator==(tag) &&
                    time >= action->start && action->stop >= best) {
                    best = action->stop;
                    result = actor;
                }
            }
        }
    }
    return result;
}
