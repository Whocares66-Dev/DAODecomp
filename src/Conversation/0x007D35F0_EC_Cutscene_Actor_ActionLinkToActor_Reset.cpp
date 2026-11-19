namespace EC {
namespace Cutscene {
namespace Actor {
class ActionLinkToActor {
public:
    int Unlink();
    int Reset();
};
}
}
}
// FUNCTION: 0x007D35F0
int EC::Cutscene::Actor::ActionLinkToActor::Reset()
{
    return Unlink();
}
