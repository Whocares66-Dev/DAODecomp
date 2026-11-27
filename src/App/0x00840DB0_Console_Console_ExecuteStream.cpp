#include "Console/Console.h"
#include "WideStringStream.h"

static __forceinline void CallPrintAt(Console::Console* self, const ECBase::ECString& text, int row, int fromBottom, float seconds)
{
    self->PrintAt(const_cast<ECBase::ECString*>(&text), row, fromBottom, seconds);
}

// FUNCTION: 0x00840DB0
const ECBase::ECString& Console::Console::ExecuteStream(WideStringStream* stream, bool quiet)
{
    ECBase::ECString line;
    unsigned int lineNum = 3;
    while (!stream->AtEnd()) {
        stream->GetLine(line);
        s_result = (line + L": ") + ExecuteCommand(line.c_str(), quiet);
        if (!quiet) {
            CallPrintAt(this, s_result.c_str(), (unsigned short)lineNum, 0, s_lineDuration);
        }
        ++lineNum;
    }
    s_result.Assign(L"Executed stream");
    return s_result;
}
