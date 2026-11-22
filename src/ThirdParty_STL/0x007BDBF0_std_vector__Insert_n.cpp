// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x007BDB20 std::uninitialized_fill_n cannot be right because the VC8 vector header calls vector::_Ufill at this site; the previously matched 0x007BDB20 file instantiates vector::_Ufill. Candidate has 0 bytes different; score 4 is solely this reference name mismatch.
#include <vector>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer();
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer();
    SynchSafePointer& operator=(const SynchSafePointer& other);
};
}
namespace GUI { namespace HeadPreset {
struct ModelWeight {
    Multithreading::SynchSafePointer<void> model;
    float weight;
};
} }
// FUNCTION: 0x007BDBF0 std::vector<GUI::HeadPreset::ModelWeight>::_Insert_n
template class std::vector<GUI::HeadPreset::ModelWeight>;

