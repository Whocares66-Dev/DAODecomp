struct CProjectile {
    char pad0[0x448];
    int state;
    char pad1[0x468 - 0x44c];
    float distanceFlown;

    int BeginCessation();
    void UpdateFlying(float step);
    void UpdateImpactTimer(float dt);
    int UpdateCessation(float dt);
    void Update(float param_1);
};

// FUNCTION: 0x007E9630
void CProjectile::Update(float param_1)
{
    if (1000.0 < distanceFlown) {
        BeginCessation();
    }
    switch (state) {
    case 1:
        return;
    case 2:
        UpdateFlying(param_1);
        return;
    case 3:
        UpdateImpactTimer(param_1);
        return;
    case 4:
        UpdateCessation(param_1);
        return;
    }
    return;
}
