#include <time.h>
union TimeValue { __int64 value; struct { unsigned low; int high; } parts; };
class FeslDateTime {
public:
    void FUN_0041DB20(unsigned low, int high);
    void vfunction3();
};
// FUNCTION: 0x00422BC0
void FeslDateTime::vfunction3() {
    TimeValue now;
    _time64(&now.value);
    FUN_0041DB20(now.parts.low, now.parts.high);
}
