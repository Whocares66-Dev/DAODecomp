void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
class ECString {
public:
 int unk0; void* data4; int unk8, unkC, unk10, unk14; unsigned capacity18;
 static void __cdecl Format(void*, unsigned short*, ...);
};
}
namespace GraphicsStructures {
struct NodeVec { unsigned f0, f4, f8; };
class PHYToXMLBuilder {
public:
 char pad0[8]; NodeVec nodes8; int unk14, unk18, unk1C; ECBase::ECString str20;
 bool SetAttribute(void*, void*, void*);
 void SetSphericalTwistLimits(float*, float*);
};
}
// FUNCTION: 0x005AE6E0
void GraphicsStructures::PHYToXMLBuilder::SetSphericalTwistLimits(float* a, float* b)
{
 static const wchar_t* s_TwistLimit = L"TwistLimit";
 ECBase::ECString* s = &str20;
 ECBase::ECString::Format(s, (unsigned short*)L"%f %f %f %f %f %f", (double)a[0], (double)a[1], (double)a[2], (double)b[0], (double)b[1], (double)b[2]);
 void* value;
 if (s->capacity18 >= 8) value = s->data4; else value = &s->data4;
 NodeVec* p = &nodes8;
 __declspec(align(64)) unsigned last = p->f8;
 if (p->f4 > last) _invalid_parameter_noinfo();
 NodeVec* v = p;
 struct { unsigned a; unsigned b; } volatile tmp;
 tmp.b = last;
 if (last <= p->f4) _invalid_parameter_noinfo();
 p = (NodeVec*)(last - 4);
 if (!((unsigned)p < v->f8)) _invalid_parameter_noinfo();
 SetAttribute(*(void**)p, (void*)s_TwistLimit, value);
}



