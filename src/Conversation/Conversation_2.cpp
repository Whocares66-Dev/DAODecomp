#include "Conversation.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"

class GameModeDialog {
public:
    bool BeginConversation();
};

struct DialogHolder {
    char pad0[0x10];
    GameModeDialog* dialog;
};

struct AppChild {
    char pad0[0x58];
    DialogHolder* holder;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    int player;
    char pad1[0x40];
    AppChild* child;
};

extern CClientExoApp* g_clientExoApp;

namespace Gff4 {
class GenericRef {
public:
    void* image;
    unsigned int imageSize;
    unsigned int a;
    unsigned int b;
    void GetStructReader(void* out);
};


}

namespace Gff4 {
class ListRef { public: union { struct { void* base; unsigned int off; }; double alignment; }; };
unsigned int ReadDwordAt(void* base, unsigned int offset);
}
void _invalid_parameter_noinfo();

// From src/Conversation/0x007EED30_Conversation_BeginOnce.cpp
// FUNCTION: 0x007EED30
bool Conversation::BeginOnce()
{
    bool r = true;
    if (!dialogueModeEntered) {
        if (g_clientExoApp->player) {
            dialogueModeEntered = r;
            r = g_clientExoApp->child->holder->dialog->BeginConversation();
        }
    }
    return r;
}

// From src/Conversation/0x007F1100_Conversation_FirstAvailable.cpp
// FUNCTION: 0x007F1100
int Conversation::FirstAvailable(unsigned int count, unsigned int* lines)
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int line = lines[i];
            Gff4::StructReader root;
            int tmp[4];
            reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
            void* field = ((Gff4::TemplateView*)root.GetTemplateView(tmp))->FindFieldById(0x2ee2);
            int entry;
            int off = 0;
            void* refImage;
            unsigned int refSize;
            if (field == 0 || (off = *(int*)((char*)root.dataPtr + *(int*)((char*)field + 8))) == -1) {
                entry = 0;
                refImage = 0;
                refSize = 0;
            } else {
                entry = (int)root.image + *(int*)((char*)root.image + 0x18) + off;
                refImage = root.image;
                refSize = root.imageSize;
            }
            Gff4::GenericRef ref;
            Gff4::StructReader local30;
            int tmp2[4];
            unsigned int a = *(unsigned int*)(entry + 8 + line * 8);
            ref.image = refImage;
            unsigned short b = *(unsigned short*)(entry + 4 + line * 8);
            ref.b = b;
            ref.imageSize = refSize;
            ref.a = a;
            ref.GetStructReader(&local30);
            Gff4::TemplateView* view = (Gff4::TemplateView*)local30.GetTemplateView(tmp2);
            if (view->GetLabel() == 0x5952544e && IsLineAvailable(line)) {
                return (int)line;
            }
            i++;
        } while (i < count);
    }
    return -1;
}

// From src/Conversation/0x007F11F0_Conversation_FirstAvailableReply.cpp
// FUNCTION: 0x007F11F0
int Conversation::FirstAvailableReply(unsigned int count, unsigned int* lines)
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int line = lines[i];
            Gff4::StructReader root;
            int tmp[4];
            reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
            void* field = reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(tmp))->FindFieldById(0x2ee2);
            int entry;
            int off = 0;
            void* refImage;
            unsigned int refSize;
            if (field == 0 || (off = *(int*)((char*)root.dataPtr + *(int*)((char*)field + 8))) == -1) {
                entry = 0;
                refImage = 0;
                refSize = 0;
            } else {
                entry = (int)root.image + *(int*)((char*)root.image + 0x18) + off;
                refImage = root.image;
                refSize = root.imageSize;
            }
            Gff4::GenericRef ref;
            Gff4::StructReader local30;
            int tmp2[4];
            unsigned int a = *(unsigned int*)(entry + 8 + line * 8);
            ref.image = refImage;
            unsigned short b = *(unsigned short*)(entry + 4 + line * 8);
            ref.b = b;
            ref.imageSize = refSize;
            ref.a = a;
            ref.GetStructReader(&local30);
            Gff4::TemplateView* view = reinterpret_cast<Gff4::TemplateView*>(local30.GetTemplateView(tmp2));
            if (view->GetLabel() == 0x594c5052 && IsLineAvailable(line)) {
                return (int)line;
            }
            i++;
        } while (i < count);
    }
    return -1;
}

// From src/Conversation/0x007F14D0_Conversation_FirstAvailableStart.cpp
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
