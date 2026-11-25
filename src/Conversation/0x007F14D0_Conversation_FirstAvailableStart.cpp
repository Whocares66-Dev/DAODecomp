#include "ECBase/ECDynArray.h"
#include "Conversation.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
class ListRef { public: union { struct { void* base; unsigned int off; }; double alignment; }; };
unsigned int ReadDwordAt(void* base, unsigned int offset);
}
void _invalid_parameter_noinfo();

// FUNCTION: 0x007F14D0
int Conversation::FirstAvailableStart()
{
 char* dlg = reinterpret_cast<char*>(this)+0x20;
 unsigned int count = reinterpret_cast<Conversation*>(dlg)->GetStartingListCount();
 ECBase::ECDynArray<unsigned int> lines(0);
 for(unsigned int i=0; i<count; ++i) {
  Gff4::StructReader reader;
  Gff4::ListRef list;
  int tmp[4];
  reinterpret_cast<Gff4::ImageView*>(dlg)->GetRootStructReader(&reader);
  void* field = ((Gff4::TemplateView*)reader.GetTemplateView(tmp))->FindFieldById(12000);
  reader.MakeListReader(&list,field);
  lines.push_back(Gff4::ReadDwordAt(list.base,list.off+4+i*4));
 }
 return FirstAvailable(count,lines.Begin());
}

