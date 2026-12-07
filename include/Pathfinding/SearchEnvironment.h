#pragma once
#include <vector>

namespace Pathfinding
{
class SearchEnvironment
{
  public:
    SearchEnvironment() : field_0x4(false)
    {
    }
// The owner emits the checked out-of-line destructor; callers inline its empty
// body.
#ifdef PATHFINDING_SEARCH_ENVIRONMENT_IMPLEMENTATION
    virtual inline ~SearchEnvironment();
#else
    virtual ~SearchEnvironment()
    {
    }
#endif
    virtual void GetSuccessors(unsigned int node, std::vector<unsigned int> *outNodes) = 0;
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal) = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    union {
        bool field_0x4;
        bool wide;
    }; // +0x4 (+0x5..+0x7 alignment padding: a char array here would make every
       // stack environment a /GS buffer, which the exe's frames do not have)
};
} // namespace Pathfinding
