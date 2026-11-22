#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    ~wstring() throw();
};
}

namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById();
};
class StructReader {
public:
    void * GetListPtrById(void* out, unsigned int id);
    void * GetTemplateView(void* out, unsigned int fieldId);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};

}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    unsigned int dlgSize;
    char pad1[0x14];
    int startLine;
    int startStrref;

    bool Start();
    void * GetLineText(void* out, unsigned int line);
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool IsLineAmbient(unsigned int line);
    int FirstAvailableStart();
    bool PlayLine(int line);
};

// FUNCTION: 0x007F2210
bool Conversation::Start()
{
    
    Gff4::ImageView* image = reinterpret_cast<Gff4::ImageView*>(&dlgData);
    void* dlg = *(void**)image;
    if (dlg != 0 && ((unsigned int*)image)[1] > 0x1c && *(int*)dlg == 0x20464647 &&
        ((int*)dlg)[1] == 0x302e3456 && ((int*)dlg)[3] == 0x564e4f43 &&
        ((int*)dlg)[4] == 0x312e3056) {
        if (startStrref != -1) {
            struct {
                int tmp[4];
                int rootBuf[4];
                int text[10];
            } b;
            image->GetRootStructReader(b.rootBuf);
            int* p = (int*)reinterpret_cast<Gff4::StructReader*>(b.rootBuf)->GetListPtrById(b.tmp, 0x2ee2);
            unsigned int* head = *(unsigned int**)p;
            unsigned int count = head ? *head : 0;
            unsigned int i = 0;
            if (i < count) {
                do {
                    int* r = (int*)reinterpret_cast<Conversation*>(image)->GetLineText(b.text, i);
                    bool eq = r[1] == startStrref;
                    ((std::wstring*)(b.text + 2))->~wstring();
                    if (eq) {
                        startLine = i;
                        break;
                    }
                    ++i;
                } while (i < count);
            }
            if (startLine != -1) {
                unsigned char flag = 0;
                Gff4::StructReader* reader = reinterpret_cast<Conversation*>(image)->GetLine(b.rootBuf, startLine);
                void* view = reader->GetTemplateView(b.tmp, 0x2faf);
                void* field = ((Gff4::TemplateView*)view)->FindFieldById();
                unsigned char v = reader->ReadByte(field, &flag);
                return v == 0;
            }
        } else {
            int first = FirstAvailableStart();
            if (first != -1 && PlayLine(first) && startLine != -1) {
                return !reinterpret_cast<Conversation*>(image)->IsLineAmbient(startLine);
            }
        }
    }
    return false;
}


