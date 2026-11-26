namespace GraphicsStructures {
class SpriteParticle {
public:
    char pad0[0x20];
    float age, inverseLife;
    float GetPercentLifeElapsed();
};
}
// FUNCTION: 0x0053F380
float GraphicsStructures::SpriteParticle::GetPercentLifeElapsed()
{
    float r;
    if (inverseLife != -1.0f) {
        if (age < 0.0f) r = 1.0f;
        else {
            double p = (volatile float&)age * inverseLife;
            if (p >= 1.0f) r = 1.0f;
            else r = (float)p;
        }
    } else r = 0.0f;
    return r;
}


