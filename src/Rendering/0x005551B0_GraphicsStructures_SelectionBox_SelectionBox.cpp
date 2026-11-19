namespace Math {
class VectorUA4f {
public:
	float x;
	float y;
	float z;
	float w;
	VectorUA4f(float x, float y, float z, float w) throw();
	VectorUA4f(const void* src) throw();
};
}

struct VectorStorage {
	float x;
	float y;
	float z;
	float w;
};

__forceinline void* operator new(unsigned int, void* p) { __assume(p != 0); return p; }
__forceinline void operator delete(void*, void*) {}

class GraphicsDevice {
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void vfunc4();
	virtual void vfunc5();
	virtual void vfunc6();
	virtual void vfunc7();
	virtual void vfunc8();
	virtual void vfunc9();
	virtual void vfunc10();
	virtual void vfunc11();
	virtual void vfunc12();
	virtual void vfunc13();
	virtual void vfunc14();
	virtual void vfunc15();
	virtual void vfunc16();
	virtual void vfunc17();
	virtual void vfunc18();
	virtual void vfunc19();
	virtual void vfunc20();
	virtual void vfunc21();
	virtual void vfunc22();
	virtual void vfunc23();
	virtual void vfunc24();
	virtual void vfunc25();
	virtual void vfunc26();
	virtual void vfunc27();
	virtual void vfunc28();
	virtual void vfunc29();
	virtual void vfunc30();
	virtual void vfunc31();
	virtual void vfunc32();
	virtual void vfunc33();
	virtual void vfunc34();
	virtual void vfunc35();
	virtual void vfunc36();
	virtual void vfunc37();
	virtual void vfunc38();
	virtual void vfunc39();
	virtual void vfunc40();
	virtual void vfunc41();
	virtual void vfunc42();
	virtual void vfunc43();
	virtual void vfunc44();
	virtual void vfunc45();
	virtual void vfunc46();
	virtual void vfunc47();
	virtual void vfunc48();
	virtual void vfunc49();
	virtual void vfunc50();
	virtual void vfunc51();
	virtual void vfunc52();
	virtual void vfunc53();
	virtual void vfunc54();
	virtual void vfunc55();
	virtual void vfunc56();
	virtual void vfunc57();
	virtual void RegisterOperation(void* op);
};

extern GraphicsDevice* g_graphics;

class IGameRenderOperation {
public:
	virtual ~IGameRenderOperation() {}
	virtual void Execute() = 0;
	virtual void Restore() = 0;
};

namespace GraphicsStructures {

struct SelectionBoxVertex {
	float x, y, z;
	int extra[2];
};

class SelectionBox : public IGameRenderOperation {
public:
	SelectionBox(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
	virtual ~SelectionBox();
	virtual void Execute();
	virtual void Restore();
	bool unk4;
	char pad5[3];
	SelectionBoxVertex vertices[5];
	void* materialInstance;
	void* drawBatch;
	void* vertexBuffer;
	bool visible;
	void CreateGraphics();
};
}

// FUNCTION: 0x005551B0
GraphicsStructures::SelectionBox::SelectionBox(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
	this->drawBatch = 0;
	this->vertexBuffer = 0;
	this->visible = false;
	this->unk4 = true;
	g_graphics->RegisterOperation(this);
	unsigned char* p = (unsigned char*)&this->vertices[0] + 0x10;
	int i = 5;
	do {
		VectorStorage local;
		void* src = new (&local) Math::VectorUA4f(0.0f, 0.0f, 1.0f, 1.0f);
		new (p - 0x10) Math::VectorUA4f(src);
		p[0] = b;
		p[1] = g;
		p[2] = r;
		p[3] = a;
		p += 0x14;
		i = i - 1;
	} while (i != 0);
	this->CreateGraphics();
}
