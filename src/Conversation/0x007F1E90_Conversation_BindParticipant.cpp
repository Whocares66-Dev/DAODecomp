class CAmbientDialogManager {
public:
    static CAmbientDialogManager* Get();
    void Clear(unsigned int a, unsigned int b, unsigned int c);
};

class Conversation {
public:
    void * FindParticipant(unsigned int participantId);
    void AddParticipant(unsigned int objectId);
    static void __cdecl BindObjectForSceneByObjectId(unsigned int objectId);
    bool BindParticipant(unsigned int objectId);
};

// FUNCTION: 0x007F1E90
bool Conversation::BindParticipant(unsigned int objectId)
{
    AddParticipant(objectId);
    char* p = reinterpret_cast<char*>(FindParticipant(objectId));
    if (p[4] == 0) {
        CAmbientDialogManager::Get()->Clear(objectId, 0, 0);
        BindObjectForSceneByObjectId(objectId);
        *reinterpret_cast<float*>(p + 0xc) = 0.0f;
        *reinterpret_cast<int*>(p + 8) = -1;
        *reinterpret_cast<int*>(p + 0x10) = -1;
        p[5] = 0;
        p[4] = 1;
    }
    return true;
}
