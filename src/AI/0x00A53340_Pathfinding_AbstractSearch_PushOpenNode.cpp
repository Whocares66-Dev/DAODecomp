namespace Pathfinding {

class AStarSearch {
public:
    void HeapPush(void* node);
    char pad0[0x50];
};

class AbstractSearch : public AStarSearch {
public:
    void PushOpenNode(void* cur, float* node, void* env, unsigned int goal);
};

struct SearchEnv;
typedef float (__thiscall *EvalFn)(SearchEnv* self, void* a, void* b, unsigned int c);
struct SearchVtbl {
    void* s0;
    void* s1;
    EvalFn eval;
};
struct SearchEnv {
    SearchVtbl* vt;
};

}

// FUNCTION: 0x00A53340
void Pathfinding::AbstractSearch::PushOpenNode(void* cur, float* node, void* env, unsigned int goal)
{
    SearchEnv* e = (SearchEnv*)env;
    float g = ((float*)cur)[1];
    void* np = ((void**)node)[2];
    void* cp = ((void**)cur)[2];
    float gn = node[1] = e->vt->eval(e, cp, np, goal) + g;
    void* np2 = ((void**)node)[2];
    float h2 = e->vt->eval(e, np2, (void*)goal, goal);
    node[0] = h2 * 1.2000000476837158 + gn;
    ((void**)node)[3] = ((void**)cur)[2];
    HeapPush(node);
}
