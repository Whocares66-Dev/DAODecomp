extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class SpeedTreeWorld;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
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

    T* first;
    T* last;
    static T s_default;
};
}

namespace GraphicsStructures {

class SpeedTreeWorld {
public:
    class WindProxy {
    public:
        void UpdateWind();
    };

    void UpdateWindProxies();

    char pad0[0x10];
    ECBase::ECDynArray<WindProxy*> windProxies;   // +0x10
};

// FUNCTION: 0x005324E0
void SpeedTreeWorld::UpdateWindProxies()
{
    unsigned int count = windProxies.size();
    for (unsigned int i = 0; i < count; ++i) {
        (*windProxies.At(i))->UpdateWind();
    }
}

}
