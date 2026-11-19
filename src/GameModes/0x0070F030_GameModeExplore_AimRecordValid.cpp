class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct AimRecord {
    int pad0[4];
    int kind;
    unsigned int objectId;
    char flag;
};

// keeps its own GameModeExplore: C2664 'GameModeExplore::ValidTarget' : cannot convert parameter 1 from 'int' to 'void *'
class GameModeExplore {
public:
    bool ValidTarget(int object, unsigned char flags);
    bool AimRecordValid(AimRecord* record, unsigned char flags);
};

// FUNCTION: 0x0070F030
bool GameModeExplore::AimRecordValid(AimRecord* record, unsigned char flags)
{
    if (record != 0) {
        if (record->kind != 0) {
            if (record->kind == 1 && record->flag != 0) {
                unsigned char bits = (unsigned char)(flags >> 5);
                return bits & record->kind;
            }
            if (record->kind == 2) {
                int object = g_clientExoApp->GetObjectById(record->objectId);
                return ValidTarget(object, flags);
            }
        }
    }
    return false;
}
