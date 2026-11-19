namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    int unk0;
    float maxBendAngle;
    void SetMaxBendAngle(float angle);
};
}

// FUNCTION: 0x00A55D10
void GraphicsStructures::CSpeedTreeWind::SetMaxBendAngle(float angle)
{
    maxBendAngle = angle;
}
