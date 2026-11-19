// Candidate for 0x00689B20 SEffectsHolder::RunEventScript. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCArea {
public:
    void RunAreaEventScript(void* event);
};

class SEffectsHolder {
public:
    char pad0[0xcc];
    void RunEventScript(int event_id);
};

// FUNCTION: 0x00689B20
void SEffectsHolder::RunEventScript(int event_id)
{
    ((CCArea*)((char*)this - 0xcc))->RunAreaEventScript((void*)event_id);
}
