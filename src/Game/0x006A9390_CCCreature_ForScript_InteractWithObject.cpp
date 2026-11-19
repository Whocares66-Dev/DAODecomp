class CCObject {
public:
    int GetCurrentCommandType();
};

class CCCreature : public CCObject {
public:
    int pad0[0xC74 / 4];
    unsigned int unkC74;
    unsigned int unkC78;
    unsigned int unkC7C;
    unsigned char unkC80;
    void QueueInteractCommand(int otherId, int initiator, bool skipReposition);
    void ForScript_InteractWithObject(int a1, int a2, int a3, int a4, int a5, unsigned char a6, bool a7);
};

// FUNCTION: 0x006A9390
void CCCreature::ForScript_InteractWithObject(int a1, int a2, int a3, int a4, int a5, unsigned char a6, bool a7)
{
    unkC74 = a3;
    unkC78 = a4;
    unkC7C = a5;
    unkC80 = a6;
    if (GetCurrentCommandType() != 0x25)
    {
        QueueInteractCommand(a1, a2, a7);
    }
}
