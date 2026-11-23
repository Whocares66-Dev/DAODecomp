#include <memory>
#include <string.h>
#include "Pathfinding/NodeWordTable.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <Pathfinding/SearchEnvironment.h>
namespace Pathfinding {
class FineSearch : public NodeWordTable { public: int NodeState(unsigned node); void BuildPath(SearchEnvironment* environment, unsigned endNode, std::vector<unsigned>* outPath); };
}
using namespace Pathfinding;
struct PathVectorAccess : std::vector<unsigned> {
    using std::vector<unsigned>::_Myfirst;
    using std::vector<unsigned>::_Mylast;
    using std::vector<unsigned>::_Myend;
};
__forceinline unsigned pathSize(std::vector<unsigned>* path) { return static_cast<PathVectorAccess*>(path)->_Myfirst == 0 ? 0 : static_cast<PathVectorAccess*>(path)->_Mylast - static_cast<PathVectorAccess*>(path)->_Myfirst; }
__forceinline unsigned pathCapacity(std::vector<unsigned>* path) { return static_cast<PathVectorAccess*>(path)->_Myfirst == 0 ? 0 : static_cast<PathVectorAccess*>(path)->_Myend - static_cast<PathVectorAccess*>(path)->_Myfirst; }
__forceinline void appendPath(std::vector<unsigned>* path, unsigned& node) {
    if (pathSize(path) < pathCapacity(path)) {
        unsigned* p = static_cast<PathVectorAccess*>(path)->_Mylast;
        *p = node;
        static_cast<PathVectorAccess*>(path)->_Mylast = p + 1;
    } else path->insert(path->end(), node);
}
__forceinline void tracePath(FineSearch* self, unsigned& endNode, std::vector<unsigned>* outPath) {
    unsigned node = endNode;
    unsigned* w = &self->NodeWordRef(node);
    unsigned dc = (*w >> 26) & 15;
    unsigned q = dc / 3;
    endNode = (((q * 3 - dc) + 1 + node) & 0xffff) + (1 - q) * 0x10000 + (node & 0xffff0000);
    for (;;) {
        if (endNode == outPath->back()) break;
        outPath->push_back(endNode);
        if (self->NodeState(endNode) != 1) break;
        w = &self->NodeWordRef(endNode);
        dc = (*w >> 26) & 15;
        q = dc / 3;
        endNode = (endNode & 0xffff0000) + ((((q * 3 - dc) + 1 + endNode) & 0xffff) + (1 - q) * 0x10000);
    }
}
// FUNCTION: 0x00A54EF0
void FineSearch::BuildPath(SearchEnvironment* environment, unsigned endNode, std::vector<unsigned>* outPath)
{
    outPath->push_back(endNode);
    tracePath(this, endNode, outPath);
    unsigned idx = 0;
    for (; idx < outPath->size(); ++idx) {
        if (environment->IsDoorCell((*outPath)[idx])) {
            endNode = (*outPath)[idx];
            if (endNode != 0xffffffff) {
                outPath->erase(outPath->begin(), outPath->end());
                appendPath(outPath, endNode);
            }
            break;
        }
    }
}

