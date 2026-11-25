#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "ECBase/ECString.h"
#include "GUTF8Util.h"
#include "gfx/GFxPlayer.h"

// out of line in the exe (0x004C3F90, the pool string's resize)
template<> void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type count);

// 0x0051F110, a free function (no header declares it yet)
void ReplaceDesignerTags(ECBase::ECString* text);

// FUNCTION: 0x0051F410
void GuiFSCommand::ReplaceDesignerTags(GuiMovie* movie, const char* text)
{
    int n = GUTF8Util::GetLength(text, -1);
    ECBase::ECString s;
    s.resize(n);
    GUTF8Util::DecodeString((wchar_t*)s.c_str(), text, -1);
    ::ReplaceDesignerTags(&s);
    movie->SetFSCommandReturnValue(GFxValue(s.c_str()));
}
