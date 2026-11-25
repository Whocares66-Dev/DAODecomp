#pragma once
// Drafted by tools/gen_headers.py for Pathfinding::FineSearch: verify and fix; every line is from what matched files prove.
// sizeof 0x58 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <vector>
#include <stddef.h>
class RelaxEnv;
namespace EC { class ITimer; }
namespace Pathfinding { class SearchEnvironment; }

namespace Pathfinding {
class FineSearch {
public:
    void BuildPath(SearchEnvironment* environment, unsigned endNode, std::vector<unsigned>* outPath);  // 0x00A54EF0
    FineSearch();  // 0x00A54EA0
    int HeapFront();  // 0x00A53850
    static bool __stdcall HeapNodeWorse(unsigned int* a, unsigned int* b);  // 0x00A53700
    void HeapPop();  // 0x00A55160
    void HeapPush(unsigned int node, unsigned int* value);  // 0x00A55220
    void HeapSiftDown(unsigned index);  // 0x00A54CD0
    float NodeF();  // 0x00A536A0
    int NodeState(unsigned int node);  // 0x00A54B30
    void PushOpenNode(unsigned parent, unsigned node, SearchEnvironment* cost, unsigned goal);  // 0x00A552E0
    void RelaxOpenNode(unsigned p1, unsigned p2, RelaxEnv* env, unsigned p4);  // 0x00A55480
    bool Search(SearchEnvironment* environment, unsigned start, unsigned goal, std::vector<unsigned>* outPath, EC::ITimer* timer, float timeLimit, int width);  // 0x00A555B0
    void SiftUpNode(unsigned node);  // 0x00A55280
    void HeapSiftUp(unsigned int index);  // 0x00A54B80

    char pad_0000[0x24];  // +0x0 nothing proves a field here
    std::vector<unsigned> heap;  // +0x24
    int unk34;  // +0x34
    int unk38;  // +0x38
    int expansions;  // +0x3C
    unsigned int keptNode;  // +0x40 structs.csv
    float keptH;  // +0x44
    std::vector<unsigned int> successors;  // +0x48 structs.csv
};
}
typedef char Pathfinding__FineSearch_off_heap[offsetof(Pathfinding::FineSearch, heap) == 0x24 ? 1 : -1];
typedef char Pathfinding__FineSearch_off_unk34[offsetof(Pathfinding::FineSearch, unk34) == 0x34 ? 1 : -1];
typedef char Pathfinding__FineSearch_off_unk38[offsetof(Pathfinding::FineSearch, unk38) == 0x38 ? 1 : -1];
typedef char Pathfinding__FineSearch_off_expansions[offsetof(Pathfinding::FineSearch, expansions) == 0x3C ? 1 : -1];
typedef char Pathfinding__FineSearch_off_keptNode[offsetof(Pathfinding::FineSearch, keptNode) == 0x40 ? 1 : -1];
typedef char Pathfinding__FineSearch_off_keptH[offsetof(Pathfinding::FineSearch, keptH) == 0x44 ? 1 : -1];
typedef char Pathfinding__FineSearch_off_successors[offsetof(Pathfinding::FineSearch, successors) == 0x48 ? 1 : -1];
typedef char Pathfinding__FineSearch_size[sizeof(Pathfinding::FineSearch) == 0x58 ? 1 : -1];
