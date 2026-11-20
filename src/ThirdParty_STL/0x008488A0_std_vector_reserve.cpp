#include <vector>
namespace TexManager { class TexturePool { public: struct Spec { int data[6]; }; }; }
template<> void std::vector<TexManager::TexturePool::Spec>::reserve(unsigned int);
class Core {
public:
    std::vector<TexManager::TexturePool::Spec> values;
    template<class T> void VectorReserveIfLarger(unsigned int count);
};
// FUNCTION: 0x008488A0
 template<class T> void Core::VectorReserveIfLarger(unsigned int count) {
    if (count > values.size()) values.reserve(count);
}
template void Core::VectorReserveIfLarger<TexManager::TexturePool::Spec>(unsigned int);
