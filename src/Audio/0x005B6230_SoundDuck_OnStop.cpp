class SoundDuck {
public:
    char pad0[0x44];
    bool unk44;
    void OnStop();
};
// FUNCTION: 0x005B6230
void SoundDuck::OnStop()
{
    unk44 = true;
}
