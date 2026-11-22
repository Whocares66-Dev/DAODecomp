namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct FxTicker {
    void* io; int mode; int endian; char active; char pad[0x1f];
    void (*callback)(float); float threshold; int counter; float divisor, current, last;
    FxTicker* FUN_00A0E350(unsigned*);
};
struct Entry {
    char* data; unsigned capacity, length; unsigned short value;
    FxTicker* FUN_00A08E60(FxTicker*);
    Entry() : data(0), capacity(0), length(0) {}
    ~Entry() { OC3Ent::Face::FxFree(data, capacity); data = 0; length = 0; capacity = 0; }
};
struct Bucket { Entry* data; unsigned capacity, length; void FUN_00A0EE60(Entry*); };
int __fastcall FUN_00A0E1C0(void*);
unsigned* __cdecl FUN_00A0DF50(unsigned*, unsigned short*);
struct FxFaceArchive { unsigned unk0[4]; Bucket buckets[128]; FxTicker* FUN_00A0F1E0(FxTicker*); };
// Transfers archive buckets and their entries through the ticker.
// FUNCTION: 0x00A0F1E0
FxTicker* FxFaceArchive::FUN_00A0F1E0(FxTicker* originalStream) {
    FxTicker* stream = originalStream;
    unsigned i;
    unsigned count = 0;
    if (stream->mode == 4 || stream->mode == 2 || stream->mode == 3) count = FUN_00A0E1C0(this);
    stream->FUN_00A0E350(&count);
    bool saving = stream->mode == 4 || stream->mode == 2 || stream->mode == 3;
    if (saving) {
        for (i = 0; i < 128; ++i) {
            if (buckets[i].length) {
                stream->FUN_00A0E350(&i);
                Bucket& bucket = buckets[i];
                unsigned length = bucket.length;
                stream->FUN_00A0E350(&length);
                Entry* p = bucket.data;
                Entry* end = p + bucket.length;
                for (; p != end; ++p) {
                    FxTicker* t = p->FUN_00A08E60(originalStream);
                    FUN_00A0DF50((unsigned*)t, &p->value);
                    if (t->callback) {
                        t->counter += 2;
                        float v = (float)t->counter / t->divisor;
                        t->current = v;
                        if (v - t->last >= t->threshold) { t->callback(v); t->last = t->current; }
                    }
                }
            }
        }
    }

    if (!saving && (stream->mode == 0 || stream->mode == 1)) {
        for (i = 0; i < count; ++i) {
            unsigned index = 0;
            unsigned length;
            stream->FUN_00A0E350(&index);
            length = 0;
            stream->FUN_00A0E350(&length);
            for (unsigned j = 0; j < length; ++j) {
                Entry entry;
                FxTicker* t = entry.FUN_00A08E60(stream);
                FUN_00A0DF50((unsigned*)t, &entry.value);
                if (t->callback) {
                    t->counter += 2;
                    float v = (float)t->counter / t->divisor;
                    t->current = v;
                    if (v - t->last >= t->threshold) { t->callback(v); t->last = t->current; }
                }
                buckets[index].FUN_00A0EE60(&entry);
            }
        }
    }

    if (stream->mode == 0 || stream->mode == 1) { unk0[0] = 0; unk0[1] = 0; unk0[2] = 0; unk0[3] = 0; }
    return stream;
}


