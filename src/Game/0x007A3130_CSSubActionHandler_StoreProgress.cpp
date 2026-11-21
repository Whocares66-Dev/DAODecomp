// Candidate for 0x007A3130 CSSubActionHandler::StoreProgress.

#include "SubAction.h"  // verified class header (tools/adopt.py)
class ClampedUnitFloat {
public:
    void SetValue(float value);
};



class CSSubActionHandler {
public:
    static void __stdcall StoreProgress(void *progress, void *subAction, int result);
};

// FUNCTION: 0x007A3130
void __stdcall CSSubActionHandler::StoreProgress(void *progress, void *subAction, int result)
{
    if (progress != 0 && subAction != 0) {
        if (result == 0) {
            ((ClampedUnitFloat *)progress)->SetValue(((SubAction *)subAction)->GetProgress());
            return;
        }
        if (result == 1) {
            ((ClampedUnitFloat *)progress)->SetValue(1.0f);
            return;
        }
        ((ClampedUnitFloat *)progress)->SetValue(0.0f);
    }
}
