#include <vector>

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(T* object = 0);
    SynchSafePointer(const SynchSafePointer&);
    SynchSafePointer& operator=(const SynchSafePointer&);
    ~SynchSafePointer() { Release(); }
    void Release();

    T* target;
    unsigned char weak;
};
}

namespace GUI {
class HeadPreset {
public:
    struct ModelWeight {
        Multithreading::SynchSafePointer<void> model;
        float weight;
    };
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count) {
        if (count > 0)
            this->resize(count);
    }
};
}

// HeadPreset constructs this member at +0x20. SetMorphTargetWeight calls
// ECDynArray<ModelWeight>::At on the same member.
// FUNCTION: 0x007BFD10 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray
template ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray(unsigned int);
