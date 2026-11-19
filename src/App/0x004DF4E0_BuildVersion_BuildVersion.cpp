// Candidate for 0x004DF4E0 BuildVersion::BuildVersion. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class BuildVersion {
public:
    unsigned int buildNumber;
    BuildVersion();
};

// FUNCTION: 0x004DF4E0
BuildVersion::BuildVersion()
{
    buildNumber = 0x33cf;
}
