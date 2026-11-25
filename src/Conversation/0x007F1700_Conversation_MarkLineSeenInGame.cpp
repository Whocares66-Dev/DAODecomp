#include "LocString.h"
#include "CClientExoApp.h"
#include "Conversation.h"
#include <string>
namespace std {
template<> wstring::~basic_string();
}
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

inline void PushBackUnique(ECBase::ECDynArray<unsigned int>& v, unsigned int value)
{
    if (v.IndexOf(value) == -1)
        v.push_back(value);
}


#include "CCParty.h"



extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x007F1700
void Conversation::MarkLineSeenInGame(int line)
{
    unsigned int dw = 0;
    int buf1[4];
    int buf2[4];
    Conversation* dlg = reinterpret_cast<Conversation*>(&dlgData);
    Gff4::StructReader* reader = (Gff4::StructReader *)(dlg->GetLine(buf1, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf2))->FindFieldById(0x2fae);
    if (reader->ReadDword(static_cast<unsigned int*>(field), &dw) == 2) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            PushBackUnique(party->seenLines, dlg->GetLineText(line).unk04);
        }
    }
}
