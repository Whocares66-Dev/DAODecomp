namespace SmartData {
class Attribute {
public:
    int pad0[3];
    int unkC;
    int Get();
};
}

namespace std {
template<class T>
class set {
public:
    int pad0[4];
    bool Contains(const T* key);
};
}

class CRoom;
class CCArea;
namespace Math { class Vector4f; }

class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    virtual ~CCCreature();
    SmartData::Attribute attr4;      // 0x004
    int pad14[(0xC18 - 0x14) / 4];
    std::set<unsigned int> perceivedIds;  // 0xC18

    int CanPerceive(unsigned int id, CCArea* area, CRoom* room, const Math::Vector4f& position);
    int IsStealthedHostileTo(int otherId);
    void AddPerceived(CCCreature* other, bool flag);
    int TriggerPerception(unsigned int targetId, bool partyMember, CCArea* area, CRoom* room, const Math::Vector4f& position);
};

// FUNCTION: 0x006B32A0
int CCCreature::TriggerPerception(unsigned int targetId, bool partyMember, CCArea* area, CRoom* room, const Math::Vector4f& position)
{
    if (targetId != static_cast<unsigned int>(attr4.Get())) {
        unsigned int id = targetId;
        if (!perceivedIds.Contains(&targetId)) {
            if (CanPerceive(id, area, room, position)) {
                CCCreature* other = g_clientExoApp->GetCreatureById(id);
                if (other != 0) {
                    *reinterpret_cast<unsigned char*>(&targetId) = static_cast<unsigned char>(other->IsStealthedHostileTo(attr4.Get()));
                    AddPerceived(other, *reinterpret_cast<bool*>(&targetId));
                }
                return other ? 1 : reinterpret_cast<int>(other);
            }
        }
    }
    return 0;
}
