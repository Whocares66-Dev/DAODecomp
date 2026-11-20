// Candidate for 0x0099B790 FUN_0099B790. Check: python tools/daocheck.py <this file>

struct Obj {
	int d0[3];
	int rc;			// +0xc
	void Destroy();	// 0x009802B0
};

struct Sub {
	int d[3];
	Sub& operator=(const Sub& o);	// 0x00980E50
};

struct SubB {
	int d[3];
	SubB& operator=(const SubB& o);	// 0x00983480
};

struct Holder {
	Obj* p;		// +0
	Sub s[2];	// +4: a 0xc record, then the second record at +0x10
	Holder& operator=(const Holder& o);
};

// FUNCTION: 0x0099B790
Holder& Holder::operator=(const Holder& o)
{
	Obj* n = o.p;
	n->rc++;
	Obj* old = p;
	if (--old->rc == 0) {
		old->Destroy();
	}
	p = n;
	const Sub* src = o.s;
	Sub* d = s;
	d[0] = src[0];
	reinterpret_cast<SubB*>(d + 1)->operator=(*reinterpret_cast<const SubB*>(src + 1));
	return *this;
}
