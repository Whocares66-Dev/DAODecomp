// Candidate for 0x0084AA60 TexManager::PendingLoads::PendingLoads.

#include "TexManager/PendingLoads.h"

// Out of line in the exe (0x0084A7D0).
template<> StringMap<TexManager::TextureLoadTask*, ECBase::ECString>::StringMap(TexManager::TextureLoadTask* defaultValue);

// FUNCTION: 0x0084AA60
TexManager::PendingLoads::PendingLoads() : StringMap<TextureLoadTask*, ECBase::ECString>(0), pool(0x400)
{
}
