#pragma once

// Free functions defined in CCCreature.cpp, declared here once for all users.
namespace Gff4
{
class RootedFile;
} // namespace Gff4

namespace SaveSchema
{
unsigned int MakeCRL1Template(void *);
} // namespace SaveSchema

namespace SaveSchema
{
unsigned int MakeCRE1Template(::Gff4::RootedFile *);
} // namespace SaveSchema
