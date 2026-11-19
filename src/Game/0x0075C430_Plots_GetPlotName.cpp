#include <LocString.h>
namespace Gff4 {
struct StructReader {
 int unk0, unk4, unk8; void* dataPtr;
 LocString GetLocalisedString(unsigned int fieldId, const LocString& defaultValue);
};
}
class Plots {
public:
 Gff4::StructReader* GetPlotStruct(void* out, unsigned int index);
 LocString GetPlotName(unsigned int plotIndex);
};
// FUNCTION: 0x0075C430
LocString Plots::GetPlotName(unsigned int plotIndex)
{
 Gff4::StructReader reader;
 return GetPlotStruct(&reader, plotIndex)->GetLocalisedString(0x32d0, LocString());
}
