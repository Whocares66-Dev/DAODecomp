// Candidate for 0x00A41950 CNetLayerWindow::IsBeforeIdleDeadline.

class CNetLayerWindow {
public:
    int pad0[23];
    unsigned int unk5C;
    int unk60;
    int IsBeforeIdleDeadline(unsigned int now);
};

// FUNCTION: 0x00A41950
int CNetLayerWindow::IsBeforeIdleDeadline(unsigned int now)
{
    if (unk60 == 0)
        return 1;
    return now < unk5C;
}
