#include <windows.h>

class GThread {
public:
    virtual bool Sleep(unsigned int seconds);
};

// FUNCTION: 0x00418650
bool GThread::Sleep(unsigned int seconds)
{
    ::Sleep(seconds * 1000);
    return true;
}
