namespace GUI {

class GUIPaperdoll {
public:
    void Update(float dt);
};

class GUICharGen {
public:
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    void UpdatePaperdoll(float dt);
};

}

// FUNCTION: 0x007343C0
void GUI::GUICharGen::UpdatePaperdoll(float dt)
{
    if (paperdoll110 != 0) {
        paperdoll110->Update(dt);
    }
}
