namespace GUI {
class GUIPaperdoll {
public:
    int Teardown();
    int Shutdown();
};
}
// FUNCTION: 0x007BB080
int GUI::GUIPaperdoll::Shutdown()
{
    return Teardown();
}
