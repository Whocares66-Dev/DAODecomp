void __cdecl _invalid_parameter_noinfo();
class Resource;
class Resources {
public:
    Resource* resource;
    void Release();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0; T* begin;
    T* end; T* capacity;
    static T s_default;
    unsigned size() const {
        return begin == 0 ? 0 : (unsigned)(end - begin);
    }
    T& vec_at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return begin[i];
    }
    T& operator[](unsigned i) {
        if (i < size()) return vec_at(i);
        return s_default;
    }
};
}

class CCModule {
public:
    char pad0[0x46C];
    Resources res;

    ECBase::ECDynArray<Resources> cifs;
    void ReleaseResources();
};

// FUNCTION: 0x005FF740
void CCModule::ReleaseResources()
{
    res.Release();
    for (unsigned i = 0; i < cifs.size(); ++i) {
        cifs[i].Release();
    }
}

