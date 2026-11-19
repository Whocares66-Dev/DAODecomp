// Candidate for 0x007C4930 CCWayPoint::ForScript_SetMapPinState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCWayPoint {
public:
    int pad0[0x111];          // 0x000 - 0x443
    int mapNoteEnabled;       // 0x444
    void UpdateMapNoteList();
    void ForScript_SetMapPinState(int enabled);
};

// FUNCTION: 0x007C4930
void CCWayPoint::ForScript_SetMapPinState(int enabled)
{
    mapNoteEnabled = enabled;
    UpdateMapNoteList();
}
