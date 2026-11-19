namespace GraphicsStructures {

class SpeedTreeWorld {
public:
    void* GetWindByFraction(void* position, float fraction);

    class WindProxy {
    public:
        void UpdateWind();

        int unk0;
        SpeedTreeWorld* world;   // +0x04
        void* wind;              // +0x08
        int unk0C;               // +0x0C
        float position[4];       // +0x10
        float fraction;          // +0x20
    };
};

// FUNCTION: 0x0052D0E0
void SpeedTreeWorld::WindProxy::UpdateWind()
{
    wind = world->GetWindByFraction(&position[0], fraction);
}

}
