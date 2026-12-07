#include "PCH/AIPCH.h"
#include "Pathfinding/AbstractSearch.h"
namespace Pathfinding
{
struct SearchEnv;
}

namespace Pathfinding
{
typedef float(__thiscall *EvalFn)(SearchEnv *self, void *a, void *b, unsigned int c);
}

namespace Pathfinding
{
struct SearchVtbl
{
    void *s0;
    void *s1;
    EvalFn eval;
};
} // namespace Pathfinding

namespace Pathfinding
{
struct SearchEnv
{
    SearchVtbl *vt;
};
} // namespace Pathfinding

// From src/AI/0x00A532E0_Pathfinding_AbstractSearch_AbstractSearch.cpp
// FUNCTION: 0x00A532E0
Pathfinding::AbstractSearch::AbstractSearch() : AStarSearch()
{
    neighbours.reserve(0x10);
}

// From src/AI/0x00A53340_Pathfinding_AbstractSearch_PushOpenNode.cpp
// FUNCTION: 0x00A53340
void Pathfinding::AbstractSearch::PushOpenNode(void *cur, float *node, void *env, unsigned int goal)
{
    SearchEnv *e = (SearchEnv *)env;
    float g = ((float *)cur)[1];
    void *np = ((void **)node)[2];
    void *cp = ((void **)cur)[2];
    float gn = node[1] = e->vt->eval(e, cp, np, goal) + g;
    void *np2 = ((void **)node)[2];
    float h2 = e->vt->eval(e, np2, (void *)goal, goal);
    node[0] = h2 * 1.2000000476837158 + gn;
    ((void **)node)[3] = ((void **)cur)[2];
    HeapPush(*reinterpret_cast<const Quad *>(node));
}

// From src/AI/0x00A533C0_Pathfinding_AbstractSearch_RelaxOpenNode.cpp
// FUNCTION: 0x00A533C0
void Pathfinding::AbstractSearch::RelaxOpenNode(Quad *cur, Quad *node, SearchEnvironment *env, unsigned int goal)
{
    AbstractSearch *self = this;
    unsigned int g0 = goal;
    Quad *n = node;
    float fc = cur->costSoFar;
    int a = node->id;
    int b = cur->id;
    SearchEnvironment *e = env;
    float fVar1 = fc + e->Cost(b, a, g0);
    if (node->costSoFar > fVar1)
    {
        node->priority = node->priority - (node->costSoFar - fVar1);
        node->costSoFar = fVar1;
        node->parent = cur->id;
        self->HeapUpdate(node);
    }
}

// From src/AI/0x00A53440_Pathfinding_AbstractSearch_Search.cpp
// FUNCTION: 0x00A53440
void Pathfinding::AbstractSearch::Search(SearchEnvironment *env, unsigned start, unsigned goal,
                                         std::vector<unsigned> *route, EC::ITimer *timer, float timeLimit)
{
    if (timer)
    {
        timer->Update(0.0f);
    }
    bool timedOut = false;
    Clear();
    Quad current;
    current.priority = env->Cost(start, goal, goal);
    current.costSoFar = 0.0f;
    current.id = start;
    current.parent = -1;
    expanded = 0;
    route->resize(0, 0);
    HeapPush(current);
    while (!timedOut)
    {
        Quad top;
        const Quad *__restrict front = HeapFront(&top);
        current = *front;
        unsigned id = current.id;
        HeapPop();
        ++expanded;
        if (id == goal)
        {
            goto found;
        }
        neighbours.resize(0, 0);
        env->GetSuccessors(id, &neighbours);
        std::vector<unsigned>::iterator it;
        for (it = neighbours.begin(); !(it == neighbours.end()); ++it)
        {
            Quad next;
            next.id = *it;
            switch (NodeState(&next))
            {
            case 0:
                RelaxOpenNode(&current, &next, env, goal);
                break;
            case 2:
                PushOpenNode(&current, (float *)&next, env, goal);
                break;
            }
            if (timer && timer->SinceUpdate() > timeLimit)
            {
                timedOut = true;
                break;
            }
        }
        if (heap.size() <= 0)
            goto finished;
    }
    Clear();
    return;
found:
    BuildPath(&current, route);
finished:
    Clear();
}
