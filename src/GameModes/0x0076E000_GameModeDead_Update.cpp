// Candidate for 0x0076E000 GameModeDead::Update. Check: python tools/daocheck.py <this file>

class GameMode {
public:
    void Update(float dt);
    void ProcessGUIRequest();
};

class GameModeDead : public GameMode {
public:
    void Update(float dt);
};

// FUNCTION: 0x0076E000
void GameModeDead::Update(float dt)
{
    GameMode::Update(dt);
    GameMode::ProcessGUIRequest();
}
