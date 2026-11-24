#include "ECBase/ECString.h"


class Journal {
public:
    int pad0[0x1cc / 4];
    ECBase::ECString storyPlot;
    void SetStoryPlot(ECBase::ECString w0);
};

// FUNCTION: 0x0064DBA0
void Journal::SetStoryPlot(ECBase::ECString w0) {
    storyPlot.operator=(w0);
}
