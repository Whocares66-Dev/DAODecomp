#pragma once

namespace Pathfinding {
class SearchEnvironment {
public:
    virtual ~SearchEnvironment();  // slot 0, 0x00A45630
    virtual void GetSuccessors(unsigned int node, void* outNodes) = 0;
    virtual float Cost(unsigned int from, unsigned int to, unsigned int goal) = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    bool field_0x4;  // +0x4 base-of-matched, 2 files; also: bool wide (base-of-matched, 2 files)
    char pad_0005[0x3];  // +0x5 unproven
    void* field_0x8;  // +0x8 base-of-matched, 2 files
    void* field_0xC;  // +0xC base-of-matched, 2 files
};
}

