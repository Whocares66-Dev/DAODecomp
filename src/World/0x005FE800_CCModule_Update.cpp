class CCArea {
public:
    int Update(float dt);
};

class ArmyControl {
public:
    void UpdateCooldowns(float dt);
};

class CCModule {
public:
    CCArea* CurrentArea();
    char pad0[0x494];
    ArmyControl* armyControl;
    int Update(float dt);
};

// FUNCTION: 0x005FE800
int CCModule::Update(float dt)
{
    CCArea* area = CurrentArea();
    if (area != 0) {
        area->Update(dt);
    }
    if (armyControl != 0) {
        armyControl->UpdateCooldowns(dt);
    }
    return 1;
}
