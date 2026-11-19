namespace GraphicsStructures {
class ClothWindChannel {
public:
    void Reset(float value);
    float target;
    float value;
    float lastStep;
    float lastDt;
};
}

// FUNCTION: 0x005863E0
void GraphicsStructures::ClothWindChannel::Reset(float value)
{
    this->value = value;
    this->target = value;
    this->lastStep = 0.0f;
    this->lastDt = 0.0f;
}
