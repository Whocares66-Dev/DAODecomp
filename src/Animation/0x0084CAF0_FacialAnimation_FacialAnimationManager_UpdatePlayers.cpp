namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned count() const {
        return first == 0 ? 0 : (unsigned)(((char*)last - (char*)first) >> 2);
    }
    __forceinline T& operator[](unsigned i) {
        if (first == 0 || !(i < count())) {
            return s_default;
        }
        return first[i];
    }
};
}

namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    bool Update(double dt, unsigned char flag);
};

class FacialAnimationManager {
public:
    char pad0[0x54];
    ECBase::ECDynArray<FacialAnimationPlayer*> players;
    char pad1[0xc8 - 0x5c];
    unsigned char flagC8;
    bool UpdatePlayers(double dt);
};
}

// FUNCTION: 0x0084CAF0
bool FacialAnimation::FacialAnimationManager::UpdatePlayers(double dt)
{
    bool result = true;
    for (unsigned int i = 0; i < players.count(); ++i) {
        FacialAnimationPlayer** pp = (i < players.count())
            ? &players.first[i]
            : &ECBase::ECDynArray<FacialAnimationPlayer*>::s_default;
        bool r = (*pp)->Update(dt, flagC8);
        result = result & r;
    }
    return result;
}
