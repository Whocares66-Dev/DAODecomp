// Candidate for 0x00695C00 CCObject::SetVisibilityTarget.

class CCObject {
public:
    int pad0[0x63];
    unsigned char unk18C;
    unsigned char visibilityTarget;
    unsigned char unk18E;
    unsigned char unk18F;
    int pad1[(0x1C8 - 0x190) / 4];
    int visibilityLock;
    void SetVisibilityTarget(unsigned char visible);
};

// FUNCTION: 0x00695C00
void CCObject::SetVisibilityTarget(unsigned char visible)
{
    if (this == 0 || visibilityLock != 1) {
        visibilityTarget = visible;
    }
}
