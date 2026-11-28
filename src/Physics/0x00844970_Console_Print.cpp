// Candidate for 0x00844970 Console::Print.

namespace Console
{
class Console
{
  public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12(void *text, int channel, int flag, float seconds);
    static void *Get();
};

void Print(void *text, int channel, float seconds);
} // namespace Console

// FUNCTION: 0x00844970
void Console::Print(void *text, int channel, float seconds)
{
    ::Console::Console *console = (::Console::Console *)::Console::Console::Get();
    console->vfunction12(text, channel, 0, seconds);
}
