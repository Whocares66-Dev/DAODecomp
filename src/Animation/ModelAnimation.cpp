#include "Animation/ModelAnimation.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"

struct TrackRef {
	void* vf;
	void* vb;
	unsigned raw;
	unsigned typeWord;
};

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

// FUNCTION: 0x00815800
void* Animation::ModelAnimation::MakeTrackRef(void* out, void* arg)
{
	TrackRef* o = (TrackRef*)out;
	if (arg != 0) {
		Gff4::StructReader* reader = (Gff4::StructReader*)this;
		unsigned tmp;
		unsigned typeWord = *(unsigned short*)reader->GetFieldTypeWord(&tmp, (Gff4::Field*)arg);
		unsigned raw = reader->GetFieldRawDword((Gff4::Field*)arg);
		o->vf = ((void**)this)[0];
		o->typeWord = typeWord;
		o->vb = ((void**)this)[1];
		o->raw = raw;
		return out;
	}
	o->vf = 0;
	o->vb = 0;
	o->typeWord = 0xffffffff;
	o->raw = 0xffffffff;
	return out;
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
