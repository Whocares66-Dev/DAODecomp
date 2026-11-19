// Candidate for 0x00A41ED0 CNetLayerWindow::HasQueuedOutgoing.

class CNetLayerWindow {
public:
    int pad0[91];
    int unk16C;
    int pad1[3];
    int unk17C;
    int HasQueuedOutgoing();
};

// FUNCTION: 0x00A41ED0
int CNetLayerWindow::HasQueuedOutgoing()
{
    if (unk16C == 0 && unk17C == 0)
        return 0;
    return 1;
}
