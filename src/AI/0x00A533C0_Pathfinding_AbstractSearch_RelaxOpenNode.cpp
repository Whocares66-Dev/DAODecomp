namespace std {
template<class T>
class vector {
public:
    vector() : first(0), last(0), end(0) {}
    void FUN_0072C730(int n);
    void _Tidy();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace Pathfinding {
class AStarSearch {
public:
    AStarSearch();
    void HeapUpdate(void* node);
    char pad0[0x50];
};

class Guard {
public:
    Guard() {}
    ~Guard();
};

class AbstractSearch : public AStarSearch {
public:
    AbstractSearch();
    void RelaxOpenNode(void* cur, float* node, void* env, unsigned int goal);
    Guard unk50;
    std::vector<unsigned int> neighbours;
};
}

class RelaxEnv {
public:
    virtual void v0();
    virtual void v1();
    virtual float v2(int a, int b, unsigned int c);
};

struct RelaxCur {
    int unk0;
    float f4;
    int f8;
};

// FUNCTION: 0x00A533C0
void Pathfinding::AbstractSearch::RelaxOpenNode(void* cur, float* node, void* env, unsigned int goal)
{
    AbstractSearch* self = this;
    unsigned int g0 = goal;
    float* n = node;
    float fc = ((RelaxCur*)cur)->f4;
    int a = *(int*)&node[2];
    int b = ((RelaxCur*)cur)->f8;
    RelaxEnv* e = (RelaxEnv*)env;
    float fVar1 = fc + e->v2(b, a, g0);
    if (node[1] > fVar1) {
        node[0] = node[0] - (node[1] - fVar1);
        node[1] = fVar1;
        *(int*)&node[3] = ((RelaxCur*)cur)->f8;
        self->HeapUpdate(node);

    }
}
