#include <memory>
namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer();
    void* target;
    unsigned char weak;
};
}
namespace GUI { namespace HeadPreset {
struct ModelWeight {
    Multithreading::SynchSafePointer model;
    float weight;
};
}}
// FUNCTION: 0x007BD570 std::_Uninit_fill_n<GUI::HeadPreset::ModelWeight*,unsigned int,GUI::HeadPreset::ModelWeight>
template void std::_Uninit_fill_n(GUI::HeadPreset::ModelWeight*, unsigned int, const GUI::HeadPreset::ModelWeight&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
