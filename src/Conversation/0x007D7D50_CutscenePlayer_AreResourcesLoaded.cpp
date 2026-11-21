class Resource;

class Resources {
public:
    int State();
    static bool WaitLoaded(Resources* self);
    Resource* resource;
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned Count() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void SwapRemoveAt(unsigned int index);
    T& operator[](unsigned i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CutscenePlayer {
public:
    char pad0[0x94];
    int state;
    char pad1[0x99 - 0x98];
    unsigned char flags;
    char pad2[0x1b8 - 0x9a];
    ECBase::ECDynArray<Resources> preloads;

    char AreResourcesLoaded();
};

// FUNCTION: 0x007D7D50
char CutscenePlayer::AreResourcesLoaded()
{
    unsigned int index = 0;
    while (index < (unsigned int)preloads.Count()) {
        if (preloads[index].State() != 2) {
            if ((flags & 1) == 0) {
                return 0;
            }
            if (!Resources::WaitLoaded(&preloads[index])) {
                preloads.SwapRemoveAt(index);
                state = 6;
                return 0;
            }
        }
        index = index + 1;
    }
    return 1;
}
