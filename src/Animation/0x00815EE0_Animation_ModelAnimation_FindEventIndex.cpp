#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
class StructReader {
public:
	void* image;
	unsigned imageSize;
	unsigned typeIndex;
	void* dataPtr;
	void* GetTemplateView(void* out);
	double ReadDouble(void* field, double* default_);
	inline double ReadDoubleAt(int index, double def);
};



inline double StructReader::ReadDoubleAt(int index, double def)
{
	unsigned tv[4];
	void* field = ((TemplateView*)GetTemplateView(tv))->GetFieldByIndex(index);
	return ReadDouble(field, &def);
}

class ListReader {
public:
	unsigned* head;
	StructReader GetStructElement(unsigned int index);
	StructReader Element(unsigned int index) { return GetStructElement(index); }
	unsigned GetCount() const { unsigned* p = *(unsigned* volatile*)&head; return p ? *p : 0; }
};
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
	if (lr->head != 0) {
		count = lr->GetCount();
	}
	for (; !found && t > 0.0 && i < count; ++i) {
		Gff4::StructReader rd;
		rd = lr->GetStructElement(i);
		double dv = rd.ReadDoubleAt(0, 0.0);
		if (t > dv) {
			result = (int)i;
		} else {
			found = true;
		}
	}
	return result;
}
