#include <windows.h>
class GThread {
public:
    static int GetCPUCount();
};
// FUNCTION: 0x00418680
int GThread::GetCPUCount()
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors;
}
