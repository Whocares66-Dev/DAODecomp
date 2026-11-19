namespace std {
template<class T> class vector {
public:
    int unk[4];
    void push_back(const T& value);
};
}

namespace EC { namespace Cutscene {
class Actor {
public:
    Actor(void* gff4Struct, void* player);
    ~Actor();
    char pad0[0x1c];
    int actorId;
    char pad1[0x560 - 0x20];
};
} }

class CutscenePlayer {
public:
    char pad0[0x1c8];
    std::vector<void*> actors;

    void* AddActor(void* gff4Struct);
};

// FUNCTION: 0x007E0D20
void* CutscenePlayer::AddActor(void* gff4Struct)
{
    EC::Cutscene::Actor* actor = 0;
    actor = new EC::Cutscene::Actor(gff4Struct, this);
    if (actor->actorId != -1) {
        gff4Struct = actor;
        actors.push_back(gff4Struct);
        return actor;
    }
    gff4Struct = actor;
    delete actor;
    return 0;
}
