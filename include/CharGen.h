#pragma once
// CharGen: free functions (no this, no vftable, no RTTI) that load and release
// the character generator's rim files through ECResMan; signatures from the
// matched definitions (src/*/0x007B1740, 0x007B17E0, 0x007B1880). The rim names
// are CharGen::s_rimNames (wchar_t*[2]) and CharGen::s_rimCount, read by
// PreloadRims.
namespace CharGen
{
void PreloadRims(); // 0x007B1740
void WaitForRims(); // 0x007B17E0
void ReleaseRims(); // 0x007B1880
} // namespace CharGen
