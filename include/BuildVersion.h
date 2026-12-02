#pragma once

class BuildVersion
{
  public:
    BuildVersion();
    int GetBuildNumber() const; // 0x004621C0
    int buildNumber;            // +0x0 own, 1 files [type?]; also: unsigned int buildNumber
                                // (structs.csv, 1 files)
};
