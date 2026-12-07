#pragma once

// Free functions defined in GUIPaperdollScene.cpp, declared here once for all users.
namespace CharGen
{
void ReleaseRims();
} // namespace CharGen

namespace Online
{
void UploadCharacterInfo(bool);
} // namespace Online

namespace CharGen
{
void PreloadRims();
} // namespace CharGen

namespace CharGen
{
void WaitForRims();
} // namespace CharGen

void ForScript_PreloadCharGen();
