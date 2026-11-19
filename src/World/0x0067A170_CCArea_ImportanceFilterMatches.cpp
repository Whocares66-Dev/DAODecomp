class CCArea {
public:
    static bool __stdcall ImportanceFilterMatches(int importance, int areaMinImportance, int mode);
};

// FUNCTION: 0x0067A170
bool __stdcall CCArea::ImportanceFilterMatches(int importance, int areaMinImportance, int mode)
{
    if (importance == 1 || importance == 0) {
        if (areaMinImportance == 1 && mode == 0) {
            return importance == 0 || importance == 1;
        }
        if (areaMinImportance == 0 && mode == areaMinImportance) {
            return importance == 0;
        }
        if (areaMinImportance == 1 && mode == 1) {
            return importance == mode;
        }
    }
    return false;
}
