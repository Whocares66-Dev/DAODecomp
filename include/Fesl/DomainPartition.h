#pragma once

namespace Fesl
{

// Three slash-separated components, stored in three 33-byte arrays.
struct DomainPartition
{
    void Format(char *out);               // 0x0041E010
    void Parse(const char *path) throw(); // 0x00422E30

    char components[3][33];
};

} // namespace Fesl
