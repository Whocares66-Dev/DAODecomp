// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; NAME: 0x00574F70 std::_Uninit_fill_n<?> cannot be right because the real VC8 vector header emits std::vector<Resources>::_Ufill, and the previously matched 0x00574F70 file identifies vector<Elem4>::_Ufill.
// Resources.h supplies its own std::wstring declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)
// FUNCTION: 0x005767C0 std::vector<Resources>::_Insert_n
template class std::vector<Resources>;
