#include <vector>
namespace Pathfinding {
class FineSearch {
public:
    char pad0[0x24];
    std::vector<unsigned> open;
    void HeapSiftUp(unsigned index);
    void SiftUpNode(unsigned node);
};
}
// FUNCTION: 0x00A55280
void Pathfinding::FineSearch::SiftUpNode(unsigned node)
{
    for (unsigned index = 0; index < open.size(); ++index) {
        if (open[index] == node) {
            HeapSiftUp(index);
            return;
        }
    }
}
