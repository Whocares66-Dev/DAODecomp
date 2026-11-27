#include "GUI/GUIPaperdoll.h"

static __forceinline void CopyXYZ(Math::Vector4f& dest, const Math::Vector4f& src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

static __forceinline void CopyMorphSettings(GUI::GUIPaperdoll& dest, const GUI::GUIPaperdoll& source)
{
    // The executable copies all 50 morph settings in one block.
    const size_t begin = offsetof(GUI::GUIPaperdoll, mouthHeight);
    const size_t end = offsetof(GUI::GUIPaperdoll, tattoos);
    memcpy(reinterpret_cast<char*>(&dest) + begin,
           reinterpret_cast<const char*>(&source) + begin, end - begin);
}

// FUNCTION: 0x007BDEE0
GUI::GUIPaperdoll::GUIPaperdoll(const GUIPaperdoll& other)
    : SmartObject(other),
      unk58(other.unk58),
      paperCreature(other.paperCreature),
      flag6C(other.flag6C),
      obj70(other.obj70),
      obj74(other.obj74),
      field_0x78(other.field_0x78),
      p80(other.p80),
      p84(other.p84),
      unk88(other.unk88),
      tokenObserver(other.tokenObserver),
      flagD8(other.flagD8),
      flagD9(other.flagD9),
      tree(other.tree),
      vecF0(other.vecF0),
      attr100(other.attr100),
      field_0x11C(other.field_0x11C),
      field_0x120(other.field_0x120),
      unk140((CopyXYZ(field_0x130, other.field_0x130), other.unk140)),
      attr144(other.attr144),
      attr154(other.attr154),
      field_0x164(other.field_0x164),
      field_0x1A0((CopyXYZ(field_0x170, other.field_0x170),
                   CopyXYZ(field_0x180, other.field_0x180),
                   CopyXYZ(field_0x190, other.field_0x190), other.field_0x1A0)),
      field_0x1B0(other.field_0x1B0),
      field_0x1C0(other.field_0x1C0),
      field_0x1C4(other.field_0x1C4),
      field_0x1C8(other.field_0x1C8),
      field_0x1CC(other.field_0x1CC),
      field_0x1D0(other.field_0x1D0),
      vec1D4(other.vec1D4),
      field_0x1E4(other.field_0x1E4),
      vec1E8(other.vec1E8),
      tattoos((CopyMorphSettings(*this, other), other.tattoos)),
      lister2d0(other.lister2d0),
      field_0x2D4(other.field_0x2D4),
      field_0x2D8(other.field_0x2D8),
      commands(other.commands),
      lastMorph(other.lastMorph),
      unk2F0(other.unk2F0),
      field2F4(other.field2F4),
      morphSub2f8(other.morphSub2f8),
      morphSub2fc(other.morphSub2fc),
      screenshotPaperdoll(other.screenshotPaperdoll),
      sync310(other.sync310),
      unk318(other.unk318)
{
}
