#include "CCVisualEffectPool.h"
namespace std {
template<class A, class B> struct pair { A first; B second; };
}

namespace ECBase {
// This element specialization also exposes the out-of-line clear operation.
template<> struct ECDynArray<std::pair<unsigned int, CCVisualEffect*> > : Core::Core {
    typedef std::pair<unsigned int, CCVisualEffect*> value_type;
    int unk0; value_type* first; value_type* last; value_type* end;
public:
    void Clear(bool release);
};
}

namespace Core {
class VectorHolder {
public:
    template<class T> void GetVectorRange(void** begin, void** end);
};
}

class VfxManager {
public:
    void ReleaseListedEffects();
    char pad0[0x64];
    ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> > kept;
};

// FUNCTION: 0x0079E460
void VfxManager::ReleaseListedEffects()
{
    void* begin;
    void* end;
    ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*> >* k = &this->kept;
    ((Core::VectorHolder*)k)->GetVectorRange<int>(&begin, &end);
    char* p = (char*)begin;
    char* e = (char*)end;
    while (p < e) {
        ((CCVisualEffectPool*)this)->Release(p + 4);
        p += 8;
    }
    k->Clear(false);
}
