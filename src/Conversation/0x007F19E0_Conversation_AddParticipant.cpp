namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
};
}

struct ScriptVariable {
    unsigned int id;
    bool a;
    bool b;
    int c;
    float d;
    int e;
};

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    char pad1[0x70 - 0x24];
    std::vector<ScriptVariable> participants;
    void * FindParticipant(unsigned int participantId);
    void AddParticipant(unsigned int objectId);
};

// FUNCTION: 0x007F19E0
void Conversation::AddParticipant(unsigned int objectId)
{
    void* found = FindParticipant(objectId);
    if (found == 0) {
        ScriptVariable v;
        v.c = -1;
        v.d = 0.0f;
        v.e = -1;
        v.a = false;
        v.b = false;
        v.id = objectId;
        participants.push_back(v);
    } else {
        ((unsigned char*)found)[5] = 0;
    }
}
