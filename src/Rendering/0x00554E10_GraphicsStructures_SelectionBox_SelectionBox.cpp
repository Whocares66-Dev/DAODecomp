// Candidate for 0x00554E10 GraphicsStructures::SelectionBox::~SelectionBox. Check: python tools/daocheck.py <this file>

class IGameRenderOperation {
public:
	virtual ~IGameRenderOperation() {}
	virtual void Execute() = 0;
	virtual void Restore() = 0;
};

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
	virtual void vfunc58();
	virtual void ReleaseObject(void* obj);
};

extern GraphicsDevice* g_graphics;

namespace GraphicsStructures {
class SelectionBox : public IGameRenderOperation {
public:
	virtual ~SelectionBox();
	virtual void Execute();
	virtual void Restore();
	char pad0[0x6c];
	void* materialInstance;
	void* drawBatch;
	void ReleaseGraphics();
};
}

// FUNCTION: 0x00554E10
GraphicsStructures::SelectionBox::~SelectionBox()
{
	g_graphics->ReleaseObject(this);
	this->ReleaseGraphics();
}
