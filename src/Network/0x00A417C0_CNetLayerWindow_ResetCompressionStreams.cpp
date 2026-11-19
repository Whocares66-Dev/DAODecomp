// Candidate for 0x00A417C0 CNetLayerWindow::ResetCompressionStreams. Check: python tools/daocheck.py <this file>

struct ZStream {
    int unk0;
    int pad4[7];
    int unk20;
    int unk24;
    int pad28[4];
};

extern int DAT_00B588F0;
void* operator_new(unsigned int size);
void operator_delete(void* p);
int __cdecl deflateInit_(void* strm, int level, const char* version, int stream_size);
int __cdecl deflateReset(void* strm);
int __cdecl inflateInit_(void* strm, const char* version, int stream_size);
int __cdecl inflateReset(void* strm);

class CNetLayerWindow {
public:
    int pad0[0x948 / 4];
    ZStream* deflStream;
    ZStream* inflStream;
    void ResetCompressionStreams();
};

// FUNCTION: 0x00A417C0
void CNetLayerWindow::ResetCompressionStreams()
{
    if (deflStream == 0) {
        deflStream = (ZStream*)operator_new(0x38);
        deflStream->unk0 = 0;
        deflStream->unk20 = 0;
        deflStream->unk24 = 0;
        if (deflateInit_(deflStream, DAT_00B588F0, "1.2.3", 0x38) != 0) {
            operator_delete(deflStream);
            deflStream = 0;
        }
    } else {
        if (deflateReset(deflStream) != 0) {
            operator_delete(deflStream);
            deflStream = 0;
        }
    }

    if (inflStream == 0) {
        inflStream = (ZStream*)operator_new(0x38);
        inflStream->unk0 = 0;
        inflStream->unk20 = 0;
        inflStream->unk24 = 0;
        if (inflateInit_(inflStream, "1.2.3", 0x38) != 0) {
            operator_delete(inflStream);
            inflStream = 0;
        }
    } else {
        if (inflateReset(inflStream) != 0) {
            operator_delete(inflStream);
            inflStream = 0;
        }
    }
}
