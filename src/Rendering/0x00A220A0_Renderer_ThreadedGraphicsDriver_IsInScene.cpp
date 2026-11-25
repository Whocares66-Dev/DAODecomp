namespace Renderer {

struct CommandRing {
    int pad0[0x600010 / 4];
    int pendingCommands;
};

class ThreadedGraphicsDriver {
public:
    bool IsInScene();
    int pad0[2];
    CommandRing* commandRing;
};

}

// FUNCTION: 0x00A220A0
bool ::Renderer::ThreadedGraphicsDriver::IsInScene()
{
    int n = commandRing->pendingCommands;
    return (n > 0) ? (n > 0) : false;
}
