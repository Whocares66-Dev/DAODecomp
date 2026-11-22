#include <INetLayer.h>
#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)
// Candidate for 0x00A330D0 CNetLayer::DecodeAndDeliverFrame. Check: python tools/daocheck.py <this file>

extern int DAT_00B58E10;

// CNetLayer+4 is its application owner; this callback is folded to Stub::ReturnOne_16.
class CClientExoApp {
public:
    int DeliverFrame(int sender, void* data, unsigned int length, int flags);
};

struct z_stream_s {
    unsigned char* next_in;
    unsigned long avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned long avail_out;
    unsigned long total_out;
    int unk18[(0x38 - 0x18) / 4];
};
void* operator_new(unsigned int size);
void operator_delete(void* p);
int __cdecl uncompress(unsigned char* dest, unsigned long* decodedLength, const unsigned char* source, unsigned long sourceLen);
int __cdecl inflate(z_stream_s* strm, int flush);

class CNetLayerWindow {
public:
    int unk0[2];
    int unk8;
    int unkC;
    int unk10[(0x948 - 0x10) / 4];
    z_stream_s* deflStream;
    z_stream_s* inflStream;
};

class CNetLayer : public INetLayer {
public:
    int DecodeAndDeliverFrame(int sender, void* frame, unsigned int length);
    CClientExoApp* owner;
    CNetLayerInternal* internal;
    int initialized;
    CNetLayerWindow windows[4];
    int pad2550[(0x22954 - 0x2550) / 4];
    unsigned int unk22954[(0x4323c - 0x22954) / 4];
    unsigned int highestWindowIndex;
};

// FUNCTION: 0x00A330D0
int CNetLayer::DecodeAndDeliverFrame(int sender, void* frame, unsigned int length)
{
    unsigned int len = length;
    unsigned char* out;
    unsigned int size;
    unsigned long decodedLength;
    int usingStream;
    z_stream_s* stream;
    int result;

    if (len < (unsigned int)DAT_00B58E10)
        return 0;
    if ((((unsigned char*)frame)[7] & 4) == 0)
        return owner->DeliverFrame(sender, (unsigned char*)frame + DAT_00B58E10, length - DAT_00B58E10, 0);
    if (length < (unsigned int)DAT_00B58E10 + 4)
        return 0;
    {
        unsigned char* p = (unsigned char*)frame + DAT_00B58E10;
        decodedLength = p[0];
        decodedLength += (p[1] << 8);
        decodedLength += (p[2] << 16);
        decodedLength += (p[3] << 24);
        size = decodedLength;
    }
    if (size > 0x100000)
        return 0;
    if (size >= 0x20000)
        out = (unsigned char*)operator_new(size);
    else
        out = (unsigned char*)unk22954;
    if (out == 0)
        return 0;

    usingStream = false;
    stream = 0;
    if ((((unsigned char*)frame)[7] & 1) == 0) {
        result = uncompress(out, &decodedLength, (unsigned char*)frame + DAT_00B58E10 + 4, length - DAT_00B58E10 - 4);
    } else {
        int connection = sender;
        if (connection == -2)
            goto deliver;
        unsigned int i = 0;
        unsigned int limit = highestWindowIndex;
        CNetLayerWindow* window = windows;
        do {
            if (window->unk8 == 1 && window->unkC == connection && window->inflStream != 0) {
                stream = windows[i].inflStream;
                stream->next_in = (unsigned char*)frame + DAT_00B58E10 + 4;
                stream->avail_in = length - DAT_00B58E10 - 4;
                usingStream = true;
                stream->total_in = 0;
                stream->next_out = out;
                stream->avail_out = size;
                stream->total_out = 0;
                result = inflate(stream, 2);
                size = size - stream->avail_out;
                goto decoded;
            }
            i = i + 1;
            ++window;
        } while (i <= limit);
        goto deliver;
    }
decoded:
    if (result != 0) {
        if (size >= 0x20000)
            operator_delete(out);
        size = size * 2;
        decodedLength = size;
        if (size >= 0x20000)
            out = (unsigned char*)operator_new(size);
        else
            out = (unsigned char*)unk22954;
        if (out != 0) {
            if (!usingStream) {
                result = uncompress(out, &decodedLength, (unsigned char*)frame + DAT_00B58E10 + 4, length - DAT_00B58E10 - 4);
            } else {
                stream->next_in = (unsigned char*)frame + DAT_00B58E10 + 4;
                stream->avail_in = length - DAT_00B58E10 - 4;
                stream->total_in = 0;
                stream->next_out = out;
                stream->avail_out = size;
                stream->total_out = 0;
                result = inflate(stream, 2);
                size = size - stream->avail_out;
            }
            if (result == 0)
                goto deliver;
            if (size >= 0x20000)
                operator_delete(out);
        }
        return 0;
    }
deliver:
    result = owner->DeliverFrame(sender, out, decodedLength, 0);
    if (size >= 0x20000)
        operator_delete(out);
    return result;
}
