#include <windows.h>

class GThread {
public:
    virtual bool MSleep(unsigned int ms);
};

// FUNCTION: 0x00418670
bool GThread::MSleep(unsigned int ms)
{
    Sleep(ms);
    return true;
}
