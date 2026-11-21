namespace std {
template<class T> class list {
public:
    void push_back(const T& value);
};
}

namespace EC { namespace Cutscene { class Actor; } }
class CutscenePlayer {
public:
    EC::Cutscene::Actor* FindActorById(int id);
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    void CollectDependencies(void* list);

    class Action {
    public:
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);
        virtual void CollectDependencies(void* list);
    };

    char pad0[0x80];
    int cameraTarget;
    char pad1[0x150 - 0x84];
    CutscenePlayer* player;
    char pad2[0x518 - 0x154];
    ECBase::ECDynArray<Action*> actions;
};
}
}

// FUNCTION: 0x007D7180
void EC::Cutscene::Actor::CollectDependencies(void* list)
{
    if (cameraTarget != -1) {
        Actor* a = player->FindActorById(cameraTarget);
        if (a != 0) {
            ((std::list<Actor*>*)list)->push_back(a);
        }
    }
    for (unsigned int i = 0; i < actions.size(); ++i) {
        actions[i]->CollectDependencies(list);
    }
}

