class CCSoundObject {
public:
    char pad0[0x4A0];
    bool active;  // +0x4A0
    void Play();
    void Stop();
    void SetActive(bool active);
};

// FUNCTION: 0x007C2190
void CCSoundObject::SetActive(bool active)
{
    if (active != this->active) {
        this->active = active;
        if (active) {
            Play();
            return;
        }
        Stop();
    }
}
