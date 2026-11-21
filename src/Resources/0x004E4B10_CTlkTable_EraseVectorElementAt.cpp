#include <vector>
namespace GUI { namespace HeadPreset { struct ModelWeight { int data[3]; }; } }
namespace ECBase {
template<class T> class ECDynArray {
public:
    std::vector<T> entries;
    void RemoveAt(unsigned int index);
};
}
// FUNCTION: 0x004E4B10
template<> void ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::RemoveAt(unsigned int index)
{
    if (index < entries.size()) {
        entries.erase(entries.begin() + index, entries.begin() + index + 1);
    }
}
