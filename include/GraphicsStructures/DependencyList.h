#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::DependencyList: verify and fix; every line is from what matched files prove.
// sizeof 0x44 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "EC/ModelPlacement.h"
#include "Resources.h"
#include <vector>
#include <stddef.h>
class DependencyEntry;

namespace GraphicsStructures {
class DependencyList {
public:
    bool Load(const void* name);  // 0x005AC3D0

    stdext::hash_map<const wchar_t*, DependencyEntry> dependencies;  // +0x0
    char pad_0001[0x33];  // +0x1 nothing proves a field here
    std::vector<Resources> resources;  // +0x34
};
}
typedef char GraphicsStructures__DependencyList_off_dependencies[offsetof(GraphicsStructures::DependencyList, dependencies) == 0x0 ? 1 : -1];
typedef char GraphicsStructures__DependencyList_off_resources[offsetof(GraphicsStructures::DependencyList, resources) == 0x34 ? 1 : -1];
typedef char GraphicsStructures__DependencyList_size[sizeof(GraphicsStructures::DependencyList) == 0x44 ? 1 : -1];
