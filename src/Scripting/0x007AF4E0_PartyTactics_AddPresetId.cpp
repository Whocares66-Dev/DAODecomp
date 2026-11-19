// Candidate for 0x007AF4E0 PartyTactics::AddPresetId.

class Stub {
public:
    void* GetAddress_0xC();
};

namespace SmartData {
class Attribute {
public:
    Attribute(const int& value);
    ~Attribute();
    int pad[4];
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int IndexOf(const void* value);
};
}

namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
};
}

class PartyTactics {
public:
    int pad0[0x88 / 4];
    int presetIdList[0x1c / 4];
    void AddPresetId(int presetId);
};

// FUNCTION: 0x007AF4E0
void PartyTactics::AddPresetId(int presetId)
{
    SmartData::Attribute attr(presetId);
    void* list = ((Stub*)&presetIdList)->GetAddress_0xC();
    int idx = ((ECBase::ECDynArray<SmartData::Attribute>*)list)->IndexOf(&attr);
    if (idx == -1) {
        ((std::vector<SmartData::Attribute>*)list)->push_back(attr);
    }
}
