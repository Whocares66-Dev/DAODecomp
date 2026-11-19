// Candidate for 0x0075BCA0 Plots::IsPlotGroupType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Plots
{
public:
    static bool __stdcall IsPlotGroupType(int entryType);
};

// FUNCTION: 0x0075BCA0
bool __stdcall Plots::IsPlotGroupType(int entryType)
{
    return entryType == 0xe;
}
