// Candidate for 0x00639F80 CCParty::OnSelectionChanged. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCParty {
public:
    void OnSelectionChanged();
    void OnSelectionChanged(void* arg);
};

// FUNCTION: 0x00639F80
void CCParty::OnSelectionChanged(void* arg)
{
    ((CCParty*)((char*)this - 0x20))->OnSelectionChanged();
}
