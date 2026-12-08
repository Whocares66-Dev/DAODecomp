#pragma once
// sizeof 0x8 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
// The cutscene player's stage file: a Gff4::ImageView (image pointer and byte size) at CutscenePlayer+0xC4. Its
// methods read the pair through Gff4::ImageView::GetRootStructReader, and CutscenePlayer::GetStageBounds 0x007D2CA0
// tests it with ImageView::IsValid's checks (non-null, size > 0x1c, "GFF " and "V4.0").
#include <string>
#include <vector>
#include <stddef.h>
#include "Gff4/ImageView.h"
class Quaternion;
class Vector3f;
namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
} // namespace ECBase
namespace Math
{
class Vector4f;
}
namespace Gff4
{
class StructReader;
}

class Stage : public Gff4::ImageView
{
  public:
    Stage()
    {
    }
    Stage(void *image, unsigned int length) : Gff4::ImageView(image, length)
    {
    }
    void FindCameraByTag(Gff4::StructReader *out, const wchar_t *tag); // 0x007D1BF0
    void FindPlaceByTag(Gff4::StructReader *out, const wchar_t *tag);  // 0x007D19A0
    bool GetBounds(float *stagePosition, const Quaternion *stageOrientation, float *outMin,
                   float *outMax);                      // 0x007D2170
    Gff4::StructReader GetCameraAt(unsigned int index); // 0x007D1B50
    unsigned int GetCameraCount();                      // 0x007D1AF0
    bool GetCameraPose(size_t tagAddress, Vector3f &position, Quaternion &orientation, float &fov,
                       std::wstring &firstTag, std::wstring &secondTag, std::vector<std::wstring> &lookList,
                       unsigned &lookType); // 0x007D1EA0
    bool GetCameraPose(const ECBase::ECString &tag, Math::Vector4f &position, Quaternion &orientation, float &fov,
                       ECBase::ECString &firstTag, ECBase::ECString &secondTag,
                       ECBase::ECDynArray<ECBase::ECString> &lookList,
                       unsigned int &lookType);                               // 0x007D1EA0
    Gff4::StructReader GetPlaceAt(unsigned int index);                        // 0x007D1900
    unsigned int GetPlaceCount();                                             // 0x007D18A0
    void *GetPlaceDefaultCamera(void *out, void *placeTag);                   // 0x007D1E10
    ECBase::ECString GetPlaceDefaultCamera(const ECBase::ECString &placeTag); // 0x007D1E10
    char GetPlacePose(ECBase::ECString *tag, float *position,
                      float *orientation); // 0x007D1D40
};
typedef char Stage_size[sizeof(Stage) == 0x8 ? 1 : -1];
