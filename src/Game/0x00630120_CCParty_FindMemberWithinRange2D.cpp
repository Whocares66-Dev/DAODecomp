#include <xmmintrin.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T* begin() { return _Myfirst; }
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

class CCCreature {
public:
    int pad0[0x120 / 4];
    __m128 position;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CCParty {
public:
    int pad0[0x234 / 4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    bool FindMemberWithinRange2D(float* pos, float rangeSquared, unsigned int* outId);
};

// FUNCTION: 0x00630120
bool CCParty::FindMemberWithinRange2D(float* pos, float rangeSquared, unsigned int* outId)
{
    for (unsigned int i = 0; i < activePartyIds.size(); ++i) {
        CCCreature* c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0) {
            Vec4 d;
            *(__m128*)&d = _mm_sub_ps(*(__m128*)pos, c->position);
            float zero = 0.0f;
            float sum = d.x * d.x + d.y * d.y + zero * zero;
            if (sum < rangeSquared) {
                *outId = activePartyIds[i];
                return true;
            }
        }
    }
    *outId = 0xffffffff;
    return false;
}
