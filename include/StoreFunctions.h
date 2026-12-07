#pragma once

// Free functions defined in Store.cpp, declared here once for all users.
namespace Gff4
{
class RootedFile;
} // namespace Gff4

namespace SaveSchema
{
unsigned int MakeSTO1Template(::Gff4::RootedFile *);
} // namespace SaveSchema
