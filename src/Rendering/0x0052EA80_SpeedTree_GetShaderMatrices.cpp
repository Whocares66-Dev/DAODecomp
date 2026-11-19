// Candidate for 0x0052EA80 SpeedTree::GetShaderMatrices. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f(const void* src);
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;

    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }

    T& operator[](unsigned int i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }

    T& At(unsigned int i) {
        if (i < size()) {
            return (*this)[i];
        }
        return s_default;
    }
};
}

namespace SpeedTree {
extern Math::VectorUA4f s_lightProbeIrradiance[12];
}

// FUNCTION: 0x0052EA80
namespace SpeedTree {
void __cdecl GetShaderMatrices(ECBase::ECDynArray<Math::VectorUA4f>* dest)
{
    (&dest->At(0))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[0]));
    (&dest->At(1))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[1]));
    (&dest->At(2))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[2]));
    (&dest->At(3))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[3]));
    (&dest->At(4))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[4]));
    (&dest->At(5))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[5]));
    (&dest->At(6))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[6]));
    (&dest->At(7))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[7]));
    (&dest->At(8))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[8]));
    (&dest->At(9))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[9]));
    (&dest->At(10))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[10]));
    (&dest->At(11))->Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(&s_lightProbeIrradiance[11]));
}
}
