// Candidate for 0x00474DD0 OnlineFeatures::ApplyAddInChanges. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EclipseGame {
public:
    static EclipseGame* Get();
    void* GetAddInManager();
};

class AddInsManager {
public:
    void ApplyChanges();
};

class OnlineFeatures {
public:
    void ApplyAddInChanges(int unused);
};

// FUNCTION: 0x00474DD0
void OnlineFeatures::ApplyAddInChanges(int unused)
{
    EclipseGame* game = EclipseGame::Get();
    AddInsManager* mgr = (AddInsManager*)game->GetAddInManager();
    mgr->ApplyChanges();
}
