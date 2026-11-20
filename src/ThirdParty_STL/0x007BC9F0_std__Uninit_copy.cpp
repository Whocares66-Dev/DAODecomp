#include <memory>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer();
};
}
namespace GUI { namespace HeadPreset {
struct ModelWeight {
    Multithreading::SynchSafePointer<void> model;
    float weight;
};
} }
// FUNCTION: 0x007BC9F0 std::_Uninit_copy<GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*>
void* force_it = (void*)(GUI::HeadPreset::ModelWeight*(*)(GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*>;
