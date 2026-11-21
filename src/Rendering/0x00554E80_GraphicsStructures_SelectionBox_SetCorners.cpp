namespace Math {
class VectorUA4f {
public:
	VectorUA4f(const void* src);
};
}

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
	virtual int GetHeight();
	virtual int GetWidth();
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
	float x, y, z, w;
	unsigned char colorBgra[4];
};

class SelectionBox : public IGameRenderOperation {
public:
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
	void SetCorners(int* topLeft, int* bottomRight);
};
}

// FUNCTION: 0x00554E80
void GraphicsStructures::SelectionBox::SetCorners(int* topLeft, int* bottomRight)
{
	int x0 = *topLeft;
	double a0 = (double)x0 + (double)x0;
	float fVar1 = (float)(a0 / (float)(unsigned)g_graphics->GetWidth() - 1.0);
	GraphicsDevice* dev0 = g_graphics;
 int y0 = *(topLeft + 1);
	float fVar2 = (float)-(((double)y0 + (double)y0) / (float)(unsigned)dev0->GetHeight() - 1.0);
	int x1 = bottomRight[0];
	double a2 = (double)x1 + (double)x1;
	float fVar3 = (float)(a2 / (float)(unsigned)g_graphics->GetWidth() - 1.0);
	GraphicsDevice* dev1 = g_graphics;
 int y1 = bottomRight[1];
	double a3 = (double)y1 + (double)y1;
	float fVar4 = (float)-(a3 / (float)(unsigned)dev1->GetHeight() - 1.0);

	SelectionBoxVertex* src = this->vertices;
	SelectionBoxVertex* dst = &this->vertices[4];
	src[0].x = fVar1;
	dst[-4].y = fVar2;
	dst[-3].x = fVar3;
	dst[-2].x = fVar3;
	dst[-3].y = fVar2;
	dst[-2].y = fVar4;
	dst[-1].y = fVar4;
	dst[-1].x = fVar1;
	((Math::VectorUA4f*)&dst->x)->Math::VectorUA4f::VectorUA4f(this->vertices);
	dst->colorBgra[0] = src->colorBgra[0];
dst->colorBgra[1] = src->colorBgra[1];
dst->colorBgra[2] = src->colorBgra[2];
dst->colorBgra[3] = src->colorBgra[3];
}
