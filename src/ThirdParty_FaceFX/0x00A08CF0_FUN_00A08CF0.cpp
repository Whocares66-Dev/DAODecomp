struct Reader { unsigned words[3]; void FUN_00A08C90(unsigned*); };
namespace OC3Ent { namespace Face { void FxFree(unsigned, unsigned); } }
struct FxBuffer {
    volatile unsigned data;
    unsigned size;
    unsigned capacity;
    FxBuffer* FUN_00A08CF0(unsigned* input);
};
// Replaces the buffer contents with a newly read copy and frees the old contents.
// FUNCTION: 0x00A08CF0
FxBuffer* FxBuffer::FUN_00A08CF0(unsigned* input) {
    Reader local;
    local.FUN_00A08C90(input);
    unsigned oldData = data;
    data = local.words[0];
    unsigned oldSize = size;
    size = local.words[1];
    capacity = local.words[2];
    OC3Ent::Face::FxFree(oldData, oldSize);
    return this;
}

