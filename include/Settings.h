#pragma once
// Settings: the sound options block CContentRenderer_FMOD::Init 0x005C54B0 reads
// (the driver flags at +0x9, +0x14 and +0x15, the software channel count at
// +0x18, the init channel count at +0x1C, the stream buffer size at +0x20 and
// the ADPCM and MPEG codec limits at +0x24 and +0x28). Other fields are not
// read by any matched function.
class Settings
{
  public:
    char pad0[9];
    bool unk9;
    char padA[10];
    bool unk14, unk15;
    char pad16[2];
    int unk18, unk1C, unk20, unk24, unk28;
};
