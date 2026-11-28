#pragma once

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
    virtual ~SearchEnvironment();
#else
    virtual ~SearchEnvironment()
    {
    }
#endif
    virtual void GetSuccessors(unsigned int node, void *outNodes) = 0;
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal) = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    union {
        bool field_0x4;
        bool wide;
    }; // +0x4
    char pad_0005[0x3]; // +0x5 unproven
};
} // namespace Pathfinding
