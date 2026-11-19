// Candidate for 0x004CF1B0 ECResMan::DirectorySource::GetSortRank. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECResMan {
class DirectorySource {
public:
    char pad0[0xC0];
    char unkC0;
    bool GetSortRank();
};
}

// FUNCTION: 0x004CF1B0
bool ECResMan::DirectorySource::GetSortRank()
{
    return unkC0 != 0;
}
