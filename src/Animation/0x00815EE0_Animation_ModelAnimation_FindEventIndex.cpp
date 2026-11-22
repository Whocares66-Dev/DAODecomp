#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the companion declarations bundled with the verified headers.
#define StructReader ListStructReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef StructReader
#define TemplateView StructTemplateView
#define ImageView StructImageView
#define ListReader StructListReader
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ListReader
#undef ImageView
#undef TemplateView

inline double ReadDoubleAt(Gff4::StructReader* reader, int index, double def)
{
    unsigned tv[4];
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(tv))->GetFieldByIndex(index);
    return reader->ReadDouble(field, &def);
}

inline unsigned GetListCount(Gff4::ListReader* reader)
{
    unsigned* p = *(unsigned* volatile*)&reader->first;
    return p ? *p : 0;
}

namespace Animation {
class ModelAnimation {
public:
	int FindEventIndex(double t);
private:
	char pad0[0x38];
	Gff4::ListReader list38;
};
}

// FUNCTION: 0x00815EE0
int Animation::ModelAnimation::FindEventIndex(double t)
{
	unsigned i = 0;
	Gff4::ListReader* lr = &list38;
	bool found = false;
	unsigned count = 0;
	int result = -1;
	if (lr->first != 0) {
		count = GetListCount(lr);
	}
	for (; !found && t > 0.0 && i < count; ++i) {
		Gff4::StructReader rd;
		rd = (const Gff4::StructReader&)lr->GetStructElement(i);
		double dv = ReadDoubleAt(&rd, 0, 0.0);
		if (t > dv) {
			result = (int)i;
		} else {
			found = true;
		}
	}
	return result;
}
