#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


class TemplateView {
public:
    int GetFieldCount() const;
    void* GetFieldByIndex(int index);
};

class File {
public:
    unsigned int GetTypeAlignment(TypeWord typeWord);
    unsigned int GetStructAlignment(void* view);
};
}

// FUNCTION: 0x004D96A0
unsigned int Gff4::File::GetStructAlignment(void* view)
{
    Gff4::TemplateView* v = (Gff4::TemplateView*)view;
    unsigned int count = (unsigned int)v->GetFieldCount();
    if (count != 0) {
        unsigned int index = 0;
        while (index < count) {
            int* field = (int*)v->GetFieldByIndex((int)index);
            if (field[2] == 0) {
                return GetTypeAlignment(Gff4::TypeWord((unsigned int)field[1]));
            }
            index = index + 1;
        }
    }
    return 1;
}
