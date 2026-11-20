struct FUN_009B0470_type { unsigned unk00, unk04, unk08, unk0C, unk10; void operator=(const FUN_009B0470_type& other); };
void FUN_009B03A0(void* dst, unsigned count, void* src);
// Copies a bounded range, then copies the five fields from the source.
// FUNCTION: 0x009B0470
void FUN_009B0470_type::operator=(const FUN_009B0470_type& other) {
    if (other.unk08 < unk08 && unk0C > 0) {
        FUN_009B03A0(reinterpret_cast<void*>(other.unk00 + other.unk08 * 8),
                      unk08 - other.unk08,
                      reinterpret_cast<void*>(other.unk04 + other.unk10 * 4));
    }
    unk00 = other.unk00;
    unk04 = other.unk04;
    unk08 = other.unk08;
    unk0C = other.unk0C;
    unk10 = other.unk10;
}

