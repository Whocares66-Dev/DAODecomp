extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned Count() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
namespace EC { namespace Cutscene {
class CutscenePlayer {
public:
    int pad0[0x94/4];
    int state;
};
class Actor {
public:
    class Action {
    public:
        virtual ~Action();
        float start, stop;
        unsigned char type;
    };
    int pad0[0x150/4];
    CutscenePlayer* player;
    int unk154, unk158;
    bool hasHeadtrackingAction;
    bool headtrackingCacheValid;
    char pad15E[0x518-0x15E];
    ECBase::ECDynArray<Action*> actions;
    bool HasHeadtrackingAction();
};
}}
// FUNCTION: 0x007D09C0
bool EC::Cutscene::Actor::HasHeadtrackingAction()
{
    if (!headtrackingCacheValid) {
        hasHeadtrackingAction = false;
        for (unsigned i = 0; i < actions.Count(); ++i) {
            if (actions[i]->type == 0x1c) hasHeadtrackingAction = true;
        }
        if (player->state == 3) headtrackingCacheValid = true;
    }
    return hasHeadtrackingAction;
}
