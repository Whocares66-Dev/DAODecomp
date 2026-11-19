namespace Conversation {
int __cdecl ResolveObjectTag(void* tag, unsigned int ownerId, int a3, int index, void* a5);
}

class CutscenePlayer {
public:
    int pad0[0x244 / 4];
    unsigned int ownerId;

    unsigned int ResolveTag(void* tag, int n);
};

// FUNCTION: 0x007CD0A0
unsigned int CutscenePlayer::ResolveTag(void* tag, int n)
{
    int local;
    *((unsigned char*)&local + 3) = 0;
    return Conversation::ResolveObjectTag(tag, ownerId, 0, n, (unsigned char*)&local + 3);
}
