#pragma once

namespace Gff4 {
class ImageView {
public:
    void* GetRootStructReader(void* out);
    void* GetTemplateView(void* out, unsigned int index);
    unsigned int unk0;  // +0x0 own, 2 files; also: unsigned char* data (used, 3 files), void* data (used, 1 files), const void*[1] data (used, 1 files)
    unsigned int unk4;  // +0x4 own, 2 files; also: unsigned int size (used, 11 files), unsigned size (used, 2 files), int size (used, 1 files)
    char pad_0008[0x10];  // +0x8 unproven
    int dataBase;  // +0x18 used, 2 files; also: ? dataBase (used, 33 files)
};
}
