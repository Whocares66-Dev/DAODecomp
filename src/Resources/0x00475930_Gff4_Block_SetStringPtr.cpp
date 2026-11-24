#include <wchar.h>
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {





}

// FUNCTION: 0x00475930
void Gff4::Block::SetStringPtr(unsigned int offset, wchar_t** str)
{
    wchar_t* data = *str;
    File* f = this->file;
    int len = wcslen(data) + 1;
    void* blk = f->NewBlockFwd(TypeWord(0xe), len, data);
    this->SetChild(offset, blk);
}

