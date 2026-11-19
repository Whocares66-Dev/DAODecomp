// Candidate for 0x00554DA0 GraphicsStructures::SelectionBox::Execute.

class D3DDevice {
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
	virtual void vfunc59();
	virtual void vfunc60();
	virtual void vfunc61();
	virtual void vfunc62();
	virtual void vfunc63();
	virtual void vfunc64();
	virtual void vfunc65();
	virtual void vfunc66();
	virtual void vfunc67();
	virtual void vfunc68();
	virtual void vfunc69();
	virtual void vfunc70();
	virtual void vfunc71();
	virtual void vfunc72();
	virtual void vfunc73();
	virtual void vfunc74();
	virtual void vfunc75();
	virtual void vfunc76();
	virtual void vfunc77();
	virtual void vfunc78();
	virtual void vfunc79();
	virtual void vfunc80();
	virtual void vfunc81();
	virtual void vfunc82();
	virtual void vfunc83();
	virtual void vfunc84();
	virtual void vfunc85();
	virtual void* LockVB(void* vb, unsigned offset, unsigned size, unsigned flags);
	virtual void UnlockVB(void* vb);
};

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
	static D3DGraphicsDriverManager* Get();
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void vfunc4();
	virtual void vfunc5();
	virtual void vfunc6();
	virtual D3DDevice* GetDevice();
};
}

class MaterialInstance {
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void Draw(void* batch, void* viewState);
};

namespace Renderer {
void* __stdcall GetViewState(int);
}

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

struct VertexBlock {
	int d[25];
};

class SelectionBox : public IGameRenderOperation {
public:
	virtual ~SelectionBox();
	virtual void Execute();
	virtual void Restore();
	int pad0[1];
	SelectionBoxVertex vertices[5];
	void* materialInstance;
	void* drawBatch;
	void* vertexBuffer;
	bool visible;
	void ReleaseGraphics();
};
}

// FUNCTION: 0x00554DA0
void GraphicsStructures::SelectionBox::Execute()
{
	if (!this->visible) {
		return;
	}
	D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
	D3DDevice* dev = mgr->GetDevice();
	void* locked = dev->LockVB(this->vertexBuffer, 0, 0, 1);
	*(VertexBlock*)locked = *(VertexBlock*)this->vertices;
	dev->UnlockVB(this->vertexBuffer);
	void** vt = *(void***)this->materialInstance;
	void* view = Renderer::GetViewState(1);
	((void (__thiscall*)(void*, void*, void*))vt[2])(this->materialInstance, this->drawBatch, view);
}
