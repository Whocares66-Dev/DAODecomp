namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
template<class T> class vector {
public:
    int pad[4];
};
}

class Core {
public:
    template<class T> void VectorRemoveValue(const T& value);
};

class CutscenePlayer {
public:
    int lastId;
    void* FindActorById(int id);
};

// FUNCTION-ISH stub: body defined before its use
__declspec(noinline) void* CutscenePlayer::FindActorById(int id) { lastId = id; return (void*)id; }

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetModelHandle();
    void DetachCrust(int hostActorId, int crustActorId);

    char pad0[0x150];
    CutscenePlayer* player;
    char pad1[0x4F8 - 0x154];
    std::vector<unsigned int> crustActorIds;
    int crustTarget;
    unsigned char crustApplied;
};
}
}

// FUNCTION: 0x007D4410
void EC::Cutscene::Actor::DetachCrust(int hostActorId, int crustActorId)
{
    Actor* host = (Actor*)player->FindActorById(hostActorId);
    Actor* crust = (Actor*)player->FindActorById(crustActorId);
    if (host != 0 && crust != 0) {
        int* a = (int*)host->GetModelHandle();
        int* b = (int*)crust->GetModelHandle();
        if (a != 0 && b != 0) {
            ((void (__thiscall*)(int*, void*))(*(int**)a)[0xe0 / 4])(a, b);
            ((void (__thiscall*)(int*, void*))(*(int**)a)[0xd8 / 4])(a, b);
            ((void (__thiscall*)(int*, int))(*(int**)b)[0xa0 / 4])(b, 1);
            crust->crustApplied = 0;
            crust->crustTarget = -1;
            ((Core*)&host->crustActorIds)->VectorRemoveValue((void*)crustActorId);
        }
    }
}
