namespace GUI {

class ScaleformManager {
public:
    int unk0;
};

class GUISystem {
public:
    int pad0[0x120 / 4];
    ScaleformManager* scaleformManager;
    bool HandleMessage_Message(int message);
};

}

namespace Messages {
    bool Send(int message, GUI::ScaleformManager* target);
}

// FUNCTION: 0x00523920
bool GUI::GUISystem::HandleMessage_Message(int message)
{
    bool result = false;
    ScaleformManager* m = scaleformManager;
    if (m != 0) {
        result = Messages::Send(message, m);
    }
    return result;
}
