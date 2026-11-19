class CCObject {
public:
    void SetFade(float alpha, bool flag);
};

class GameModeDialog {
public:
    int pad0[0x2bc / 4];
    bool finished;
    void* GetCameraPartner();
    void MarkFinished();
};

// FUNCTION: 0x0068D810
void GameModeDialog::MarkFinished()
{
    CCObject* cam = (CCObject*)GetCameraPartner();
    if (cam != 0) {
        cam->SetFade(1.0f, false);
    }
    finished = true;
}
