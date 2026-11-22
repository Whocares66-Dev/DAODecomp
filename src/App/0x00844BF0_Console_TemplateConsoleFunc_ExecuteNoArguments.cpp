#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

namespace Console {
class TemplateConsoleFunc {
public:
    static ECBase::ECString s_result;
    static void* ExecuteNoArguments();
};
}

// FUNCTION: 0x00844BF0
void* Console::TemplateConsoleFunc::ExecuteNoArguments()
{
    s_result.Assign(L"");
    return &s_result;
}
