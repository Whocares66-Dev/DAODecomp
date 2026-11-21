extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace ECBase { class ECString { public: bool operator==(const ECString&); }; }

namespace EC {
namespace Cutscene {
class Actor {
public:
    ECBase::ECString tag;
};
}
}

class CutscenePlayer {
public:
    char pad0[0x1c8];
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;

    EC::Cutscene::Actor* FindActorByTag(const ECBase::ECString& tag);
};

// FUNCTION: 0x007D0510
EC::Cutscene::Actor* CutscenePlayer::FindActorByTag(const ECBase::ECString& tag)
{
    for (unsigned int i = 0; i < actors.size(); ++i) {
        EC::Cutscene::Actor* a = actors[i];
        if (a != 0 && a->tag == tag) return actors[i];
    }
    return 0;
}
