class GameMode {
public:
    void Update(float dt);
};

class GameModeLoading : public GameMode {
public:
    char pad0[0x84];
    unsigned short loadKind;

    void UpdateGameLoad();
    void Worker(float dt);
    void UpdateAreaListSwap();
    void UpdateLightLoading();
    void AreaLoadSteps();
    void UpdateAreaTransition();
    void Update(float dt);
};

// FUNCTION: 0x006C9680
void GameModeLoading::Update(float dt)
{
    switch (loadKind) {
    case 2:
    case 8:
        UpdateGameLoad();
        GameMode::Update(dt);
        return;
    case 3:
        Worker(dt);
        GameMode::Update(dt);
        return;
    case 4:
        UpdateAreaListSwap();
        GameMode::Update(dt);
        return;
    case 5:
        UpdateLightLoading();
        GameMode::Update(dt);
        return;
    case 6:
        AreaLoadSteps();
        GameMode::Update(dt);
        return;
    case 7:
        UpdateAreaTransition();
        break;
    }
    GameMode::Update(dt);
}
