// Candidate for 0x00707B80 GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked.

namespace ECBase {
class ECString {
public:
    int pad[10];
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[sizeof(T) == 4 ? 4 : 10];
};
}

class Resources {
public:
    ~Resources();
    int unk0;
};

namespace GUI {
class GUIScene {
public:
    ~GUIScene();
    int pad0[48];
};

class GUIAchievementUnlocked : public GUIScene {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0C0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0E8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr110;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr138;
    Resources iconRes;
    ~GUIAchievementUnlocked();
};
}

// FUNCTION: 0x00707B80
GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked()
{
}
