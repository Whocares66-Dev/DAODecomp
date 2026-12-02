#include "ResourceArray.h"

// The standard-library members ResourceArray.cpp calls out of line (declared there without a body).

typedef std::vector<Resource> ResourceVector;

// FUNCTION: 0x004CD710 std::vector<Resource>::erase
template __declspec(noinline) ResourceVector::iterator ResourceVector::erase(ResourceVector::iterator, ResourceVector::iterator);

// FUNCTION: 0x004CDA60 std::vector<Resource>::resize
template __declspec(noinline) void ResourceVector::resize(ResourceVector::size_type, Resource);
