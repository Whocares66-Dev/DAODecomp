namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n);
    ~vector();
};
}

class Stub {
public:
    Stub();
    ~Stub();
    int value;
};

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0), y(0.0), z(0.0) {}
};
}

struct DlgData {
    void* data;
    unsigned int size;
    DlgData() : data(0), size(0) {}
};

class Conversation {
public:
    struct Participant;
    std::wstring name;
    Stub resourceHandle;
    DlgData dlg;
    unsigned int ownerId;
    unsigned int otherId;
    unsigned int playerId;
    unsigned char dialogueModeEntered;
    unsigned char ambient;
    int currentLine;
    int startLine;
    int startStrref;
    std::wstring unk44;
    std::vector<unsigned int> usedLines;
    std::vector<Participant> participants;
    Math::Vector4f cameraTurnOffset;
    int passedLineCount;
    bool ending;
    Conversation();
};

// FUNCTION: 0x007F1850
Conversation::Conversation()
    : ownerId(0xffffffff), otherId(0xffffffff),
      playerId(0xffffffff), dialogueModeEntered(0), ambient(0), currentLine(-1), startLine(-1),
      startStrref(-1), unk44(), usedLines(0), participants(0), ending(false)
{
}
