#pragma once

// Free functions defined in CCObject.cpp, declared here once for all users.
namespace Gff4
{
class Template;
} // namespace Gff4

namespace SaveSchema
{
void AddObjectEventScriptField(::Gff4::Template *, void *);
} // namespace SaveSchema

namespace SaveSchema
{
void AddCommandListAndActionQueueFields(::Gff4::Template *, void *);
} // namespace SaveSchema

namespace SaveSchema
{
void AddObjectNameField(::Gff4::Template *, void *);
} // namespace SaveSchema
