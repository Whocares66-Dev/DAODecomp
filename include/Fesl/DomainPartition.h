#pragma once

namespace Fesl
{

// Three slash-separated components, stored in three 33-byte arrays.
struct DomainPartition
{
    void FUN_0041E010(char *out);                // 0x0041E010
    void FUN_00422E30(const char *path) throw(); // 0x00422E30

    char components[3][33];
};

} // namespace Fesl
