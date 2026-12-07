#pragma once

// Free functions defined in FxLinkFn.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxArchive;
} // namespace Face
} // namespace OC3Ent
namespace OC3Ent
{
namespace Face
{
class FxFaceGraphNode;
} // namespace Face
} // namespace OC3Ent
namespace OC3Ent
{
namespace Face
{
class FxName;
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
FxArchive & FUN_00A11620(FxArchive &, FxFaceGraphNode *&);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
int GetLinkFunctionType(const FxName &);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A12450();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A12960();
} // namespace Face
} // namespace OC3Ent
