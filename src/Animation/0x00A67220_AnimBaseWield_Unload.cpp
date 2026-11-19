// Candidate for 0x00A67220 AnimBaseWield::Unload. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimBase {
public:
    void Unload();
};

class AnimBaseWield : public AnimBase {
public:
    void UnloadWeapons();
    void Unload();
};

// FUNCTION: 0x00A67220
void AnimBaseWield::Unload()
{
    UnloadWeapons();
    AnimBase::Unload();
}
