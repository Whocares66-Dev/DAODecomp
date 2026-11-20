// Candidate for 0x0084C220 TexManager::TGA::DecodeRLE.

#include <string.h>

void* __cdecl operator_new(unsigned int size);
void __cdecl operator delete(void*);

namespace TexManager {
struct TGAHdr {
    int pad0[3];
    unsigned short width;
    unsigned short height;
};
struct TGAFmt {
    int srcBpp;
    int dstBpp;
};
struct TGA {
    static void* __cdecl DecodeRLE(const void* pixels, const void* header, const void* format);
};
}

// FUNCTION: 0x0084C220
namespace TexManager {
void* __cdecl TGA::DecodeRLE(const void* pixels, const void* header, const void* format)
{
    const unsigned char* src = (const unsigned char*)pixels;
    const TGAHdr* h = (const TGAHdr*)header;
    const TGAFmt* f = (const TGAFmt*)format;
    unsigned size = (unsigned)h->height * (unsigned)h->width * (unsigned)f->dstBpp;
    int pad = f->dstBpp - f->srcBpp;
    unsigned char* p = (unsigned char*)operator_new(size);
    unsigned out = 0;
    if (p != 0) {
    unsigned pos = 0;
    unsigned char* dst = (unsigned char*)operator_new(f->srcBpp);
    do {
        unsigned char bVar2 = src[pos];
        pos++;
        if (bVar2 < 0x80) {
            bVar2 = bVar2 + 1;
            unsigned uVar3 = (unsigned)bVar2;
            if ((unsigned)f->dstBpp * uVar3 + out > size) {
                operator delete(dst);
                operator delete(p);
                return 0;
            }
            if (pad == 0) {
                memcpy(p + out, src + pos, (size_t)f->srcBpp * uVar3);
                out = out + f->srcBpp * uVar3;
                pos = pos + f->srcBpp * uVar3;
            } else {
                for (unsigned short i = 0; i < (unsigned short)bVar2; ++i) {
                        memcpy(p + out, src + pos, (size_t)f->srcBpp);
                        memset(p + f->srcBpp + out, 0xff, (size_t)pad);
                        out = out + f->dstBpp;
                        pos = pos + f->srcBpp;

                }
            }
        } else {
            bVar2 = bVar2 + 0x81;
            if ((unsigned)bVar2 * (unsigned)f->dstBpp + out > size) {
                operator delete(dst);
                operator delete(p);
                return 0;
            }
            memcpy(dst, src + pos, (size_t)f->srcBpp);
            pos = pos + f->srcBpp;
            if (f->srcBpp == 3) {
                for (unsigned short i = 0; i < (unsigned short)bVar2; ++i) {
                        p[out] = dst[0];
                        p[out + 1] = dst[1];
                        p[out + 2] = dst[2];
                        p[out + 3] = 0xff;
                        out = out + 4;

                }
            } else {
                for (unsigned short i = 0; i < (unsigned short)bVar2; ++i) {
                        p[out] = dst[0];
                        p[out + 1] = dst[1];
                        p[out + 2] = dst[2];
                        p[out + 3] = dst[3];
                        out = out + 4;

                }
            }
        }
    } while (out < size);
    operator delete(dst);
    return p;
    }
    return 0;
}
}
