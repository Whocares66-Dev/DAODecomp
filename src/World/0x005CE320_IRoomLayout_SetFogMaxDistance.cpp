// Candidate for 0x005CE320 IRoomLayout::SetFogMaxDistance.

class IRoomLayout {
public:
    int pad0[0x60 / 4];
    float unk60;
    void SetFogMaxDistance(float value);
};

// FUNCTION: 0x005CE320
void IRoomLayout::SetFogMaxDistance(float value) {
    unk60 = value;
}
