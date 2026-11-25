namespace GUI {

class ScaleformManager {
public:
    int unk0;
};

}
#include "GUI/GUISystem.h"
namespace GUI {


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
