#include <vector>
#include "Elem16.h"

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    struct EdgeRecord {
        unsigned int fromBlock;
        int fromRegion;
        unsigned int toBlock;
        int toRegion;
    };
};
}

// FUNCTION: 0x00A4ED80 std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>::vector
template std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>::vector(
    const std::vector<Pathfinding::MapAbstractionBuilder::EdgeRecord>&);
