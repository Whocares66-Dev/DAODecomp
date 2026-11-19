namespace std {
template<class T> struct vector {
    int pad[4];
    void push_back(const T& v);
};
}

struct unk_8byte {
    int a;
    int b;
};

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    void* Set_0x00_Float_0x04(unsigned int a, float b);
};

class LodManager {
public:
    char pad0[0x2c];
    std::vector<unk_8byte> lists[3];
    char pad1[0xd8 - 0x5c];
    float unkD8;
    float BandDistance(int* obj, bool flag);
    void PutInBand(unk_8byte* entry, int band, int* obj);
    void UpdateObjectBand(unsigned int id);
};

// FUNCTION: 0x00618A90
void LodManager::UpdateObjectBand(unsigned int id)
{
    int* obj = (int*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        float dist = BandDistance(obj, false);
        int band = obj[0x90];
        unk_8byte buf;
        ((Stub*)&buf)->Set_0x00_Float_0x04(id, dist);
        if (dist > unkD8) {
            PutInBand(&buf, 3, obj);
            return;
        }
        if (band == 0) {
            if (g_clientExoApp->gameModeController->GetGameMode() == 0) {
                PutInBand(&buf, 0, obj);
                return;
            }
        }
        lists[band].push_back(buf);
    }
}
