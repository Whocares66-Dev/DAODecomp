void __cdecl _invalid_parameter_noinfo();

struct EdgeRec {
    unsigned int a;
    int b;
    unsigned int c;
    int d;
};

struct EdgeVec {
    int proxy;
    EdgeRec* first;
    EdgeRec* last;
    EdgeRec* end;
    EdgeRec& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void push_back(const EdgeRec& v);
};

struct NodeVec {
    int proxy;
    EdgeVec* first;
    EdgeVec* last;
    EdgeVec* end;
    EdgeVec& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x20];
    NodeVec nodes;
    void AddEdgeRecord(unsigned int fromBlock, unsigned int toBlock, int fromRegion, int toRegion);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4FE30
void MapAbstractionBuilder::AddEdgeRecord(unsigned int fromBlock, unsigned int toBlock, int fromRegion, int toRegion)
{
    EdgeRec rec;
    rec.a = fromBlock;
    rec.b = fromRegion - 1;
    rec.c = toBlock;
    rec.d = toRegion - 1;
    for (unsigned int i = 0; i < nodes[fromBlock].size(); ++i) {
        EdgeRec& e = nodes[fromBlock][i];
        if (e.a == fromBlock && e.b == rec.b && e.d == rec.d && e.c == toBlock)
            return;
    }
    nodes[fromBlock].push_back(rec);
}
