class CCArea {
public:
    int pad0[0x45C / 4];
    bool sceneActive;
    int pad1[(0x6E8 - 0x460) / 4];
    CCArea* unk6E8;
    void SetSceneActive(bool active);
    void RestorePreviousActive();
};

// FUNCTION: 0x00707020
void CCArea::RestorePreviousActive()
{
    sceneActive = false;
    if (unk6E8 != 0) {
        unk6E8->SetSceneActive(true);
    }
}
