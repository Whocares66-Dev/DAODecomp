namespace GUI {

class GUIPaperdoll {
public:
    void Update(float dt);
};

class GUICharacterRecord {
public:
    char pad0[0xc0];
    GUIPaperdoll* paperdoll;
    void UpdatePaperdoll(float dt);
};

}

// FUNCTION: 0x0073BF60
void GUI::GUICharacterRecord::UpdatePaperdoll(float dt)
{
    GUIPaperdoll* p = paperdoll;
    if (p != 0) {
        p->Update(dt);
    }
}
