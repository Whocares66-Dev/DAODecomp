#pragma once

namespace OC3Ent
{
namespace Face
{
class FxMemoryAllocationPolicy;
class FxString;

void FxSDKStartup(const FxMemoryAllocationPolicy *policy); // 0x00A09D70
void FxSDKShutdown();                                      // 0x00A09F50
unsigned int FUN_00A09F70();                               // 0x00A09F70
unsigned int FUN_00A09F80();                               // 0x00A09F80
FxString FUN_00A09F90();                                   // 0x00A09F90
FxString FUN_00A09FC0();                                   // 0x00A09FC0

} // namespace Face
} // namespace OC3Ent
