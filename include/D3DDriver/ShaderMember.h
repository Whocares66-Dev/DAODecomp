#pragma once
namespace D3DDriver
{
// Constant-table member descriptor; PackData proves a 0x1C-byte stride.
struct ShaderMember
{
    int f0, f4, f8;
    unsigned rows, columns, elements;
    int f18;
};
} // namespace D3DDriver
