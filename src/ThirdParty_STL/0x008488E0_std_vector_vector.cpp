#include <vector>
namespace TexManager { class TexturePool { public: struct Spec { int unk0, unk4, unk8, unkC, unk10, unk14; }; }; }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: ECDynArray(unsigned int n);
};
}
// FUNCTION: 0x008488E0
ECBase::ECDynArray<TexManager::TexturePool::Spec>::ECDynArray(unsigned int n) {
    if (n > 0) resize(n);
}
