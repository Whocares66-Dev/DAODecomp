#pragma once

// Free functions defined in GUIPaperdoll.cpp, declared here once for all users.
namespace GUI
{
class GUIPaperdoll;
} // namespace GUI

bool IsLogSuppressed();

void ProfileLoadTag(int);

namespace GUI
{
bool __fastcall HasSavedPlayerMorph(GUIPaperdoll *);
} // namespace GUI

void OnlineDebugOutput(int, const char *);
