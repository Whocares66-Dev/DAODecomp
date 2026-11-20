extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    int unk3;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
};
}

namespace Core {
class Core {
public:
    template<class T> int VectorIndexOf(const T& value);
};
}

namespace GUI {
class DragonAgeGUISystem {
public:
    char pad0[0x1d4];
    ECBase::ECDynArray<unsigned int> fullScreenRing;
    ECBase::ECDynArray<unsigned int> fullScreens;

    void ShowOnlyFullScreen(unsigned int sceneId);
    bool HandleMessage_CycleFullScreenGUILeftMessage(void* message);
};
}

// FUNCTION: 0x006117B0
bool GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage(void* message)
{
    if (fullScreens.size() == 1) {
        int idx = ((Core::Core*)&fullScreenRing)->VectorIndexOf<unsigned int>(*fullScreens.At(0));
        if (idx != -1) {
            unsigned int r = (fullScreenRing.size() + (unsigned int)idx - 1U) % fullScreenRing.size();
            ShowOnlyFullScreen(*fullScreenRing.At(r));
        }
    }
    return true;
}
