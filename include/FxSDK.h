#pragma once

// Free functions defined in FxSDK.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxMemoryAllocationPolicy;
} // namespace Face
} // namespace OC3Ent
namespace OC3Ent
{
namespace Face
{
class FxString;
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FxSDKStartup(const FxMemoryAllocationPolicy *);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FxSDKShutdown();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
unsigned int FUN_00A09F70();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
unsigned int FUN_00A09F80();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
FxString FUN_00A09F90();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
FxString FUN_00A09FC0();
} // namespace Face
} // namespace OC3Ent
