#include <math.h>

#include "GFxStream.h"
void FUN_00915D20();
void FUN_00915C40();
void FUN_009166C0();

typedef void (__thiscall *RefillByte)(GFxStream*);
typedef bool (__thiscall *RefillBuffer)(GFxStream*, int);
typedef void (__thiscall *ReadColor)(GFxStream*, unsigned int*);

static __forceinline unsigned char& StreamBit(GFxStream* stream) {
    return reinterpret_cast<unsigned char*>(&stream->unk14)[1];
}

static __forceinline const unsigned char* Buffer(GFxStream* stream) {
    return reinterpret_cast<const unsigned char*>(stream->unk34);
}

static __forceinline unsigned char StreamByte(GFxStream* stream) {
    StreamBit(stream) = 0;
    if (stream->unk2C - stream->unk28 < 1)
        reinterpret_cast<RefillByte>(FUN_00915D20)(stream);
    return Buffer(stream)[stream->unk28++];
}

static __forceinline unsigned short StreamWord(GFxStream* stream) {
    StreamBit(stream) = 0;
    if (stream->unk2C - stream->unk28 < 2)
        reinterpret_cast<RefillBuffer>(FUN_00915C40)(stream, 2);
    int index = stream->unk28;
    unsigned short value = (Buffer(stream)[index + 1] << 8) | Buffer(stream)[index];
    stream->unk28 = index + 2;
    return value;
}

static __forceinline unsigned StreamDword(GFxStream* stream) {
    StreamBit(stream) = 0;
    if (stream->unk2C - stream->unk28 < 4)
        reinterpret_cast<RefillBuffer>(FUN_00915C40)(stream, 4);
    int index = stream->unk28;
    unsigned value = (Buffer(stream)[index + 3] << 8) | Buffer(stream)[index + 2];
    value = (value << 8) | Buffer(stream)[index + 1];
    value = (value << 8) | Buffer(stream)[index];
    stream->unk28 = index + 4;
    return value;
}

static __forceinline float ReadFixed(GFxStream* stream) {
    return (float)((int)StreamDword(stream) * (1.0 / 65536.0));
}

void FUN_00910540(GFxStream* pin, const char* fmt, ...);

struct FilterData {
    unsigned char flags;
    unsigned char blurX;
    unsigned char blurY;
    unsigned char strength;
    short angle;
    short distance;
    unsigned int color;

    FilterData& operator=(const FilterData& o);
};

static __forceinline unsigned char ReadFixed16As44(GFxStream* pin) {
    unsigned int v = StreamDword(pin);
    unsigned int hi = v >> 16;
    if (hi > 15)
        hi = 15;
    return (unsigned char)(((v >> 12) & 0xf) | (hi << 4));
}

static __forceinline unsigned char ReadFixed8As44(GFxStream* pin) {
    unsigned short v = StreamWord(pin);
    unsigned int hi = v >> 8;
    if (hi > 15)
        hi = 15;
    return (unsigned char)(((v >> 4) & 0xf) | (hi << 4));
}

static __forceinline unsigned char ReadFilterFlags(GFxStream* pin) {
    unsigned char b = StreamByte(pin);
    unsigned char f = 0;
    if (b & 0x40) f |= 0x20;
    if (!(b & 0x20)) f |= 0x40;
    if ((b & 0x0f) > 1) f |= 0x80;
    return f;
}

// Reads SWF filter records from a stream into an array of up to 4 filter descriptors.
// FUNCTION: 0x009D6AF0
unsigned int FUN_009D6AF0(GFxStream* pin, FilterData* pfilters) {
    unsigned char numFilters = StreamByte(pin);
    FUN_00910540(pin, "  filter count: %d\n", numFilters);
    unsigned int count = 0;

    if (numFilters) {
        FilterData* pcur = pfilters;
        while (numFilters--) {
            unsigned int code = StreamByte(pin);
            FilterData filter;
            filter.blurY = 0;
            filter.blurX = 0;
            filter.strength = 0x10;
            filter.angle = 0;
            filter.distance = 0;
            filter.color = 0;
            filter.flags = (unsigned char)code;

            unsigned int skip = 0;
            switch (code) {
            case 0: // DropShadow
                reinterpret_cast<ReadColor>(FUN_009166C0)(pin, &filter.color);
                filter.blurX = ReadFixed16As44(pin);
                filter.blurY = ReadFixed16As44(pin);
                {
                    float angle = (float)((double)ReadFixed(pin) * 1800.0 / 3.1415927410125732);
                    filter.angle = (short)fmod((double)angle, 3600.0);
                    float dist = ReadFixed(pin);
                    filter.distance = (short)((double)dist * 20.0);
                }
                filter.strength = ReadFixed8As44(pin);
                filter.flags |= ReadFilterFlags(pin);
                if (pfilters && count < 4) {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case 1: // Blur
                filter.blurX = ReadFixed16As44(pin);
                filter.blurY = ReadFixed16As44(pin);
                {
                    unsigned char b = StreamByte(pin);
                    filter.flags |= ((b & 0xf8) > 8) ? 0x80 : 0;
                }
                if (pfilters && count < 4) {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case 2: // Glow
                reinterpret_cast<ReadColor>(FUN_009166C0)(pin, &filter.color);
                filter.blurX = ReadFixed16As44(pin);
                filter.blurY = ReadFixed16As44(pin);
                filter.strength = ReadFixed8As44(pin);
                filter.flags |= ReadFilterFlags(pin);
                if (pfilters && count < 4) {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case 3: // Bevel
                skip = 27;
                break;
            case 4: // GradientGlow
                skip = StreamByte(pin) * 5 + 19;
                break;
            case 5: // Convolution
                {
                    unsigned int mx = StreamByte(pin);
                    unsigned int my = StreamByte(pin);
                    skip = mx * my * 4 + 13;
                }
                break;
            case 6: // ColorMatrix
                skip = 80;
                break;
            case 7: // GradientBevel
                skip = StreamByte(pin) * 5 + 19;
                break;
            default:
                FUN_00910540(pin, "Unknown filter code %d\n", code);
                break;
            }
            while (skip--)
                StreamByte(pin);
        }
    }
    return count;
}
