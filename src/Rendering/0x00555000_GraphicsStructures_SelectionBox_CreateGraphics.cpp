#include <windows.h>

namespace std {
class wstring {
public:
	int pad[7];
	wstring(const wchar_t* s);
	~wstring();
};

template<class T> class vector {
public:
	int pad[4];
	vector(unsigned count);
	void push_back(const void* value);
	void _Tidy() throw();
	~vector() { _Tidy(); }
};
}

namespace Graphics {
class MaterialObjectManager {
public:
	static MaterialObjectManager* Get();
	void* CreateInstance(std::wstring* name);
};
}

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
	virtual void* LockVB(void* vb, unsigned offset, unsigned size, unsigned flags, unsigned d, unsigned e);
	virtual void vfunc22();
	virtual void vfunc23();
	virtual void vfunc24();
	virtual void* CreateBatch(void* vec, unsigned a, unsigned b, unsigned c, void* ptr, unsigned e);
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

namespace GraphicsStructures {

unsigned int GetVertexStride(void* elements);

class VertexElement {
public:
	int pad[6];
	VertexElement();
};

struct SelectionBoxVertex {
	float x, y, z;
	int extra[2];
};

struct VertexElemEntry {
	void* vb;
	int z1;
	int z2;
	unsigned int stride;
};

class SelectionBox {
public:
	char pad0[8];
	SelectionBoxVertex vertices[5];
	void* materialInstance;
	void* drawBatch;
	void* vertexBuffer;
	bool visible;
	bool CreateGraphics();
};

// FUNCTION: 0x00555000
bool SelectionBox::CreateGraphics()
{
	if (this->drawBatch == 0) {
		Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
		{
			std::wstring name(L"ScreenSpace");
			this->materialInstance = mgr->CreateInstance(&name);
		}
		if (this->materialInstance != 0) {
			int* ptr = (int*)new VertexElement[3];
			if (ptr != 0) {
				ptr[2] = 3;
				ptr[3] = 0;
				ptr[5] = 0;
				ptr[1] = 0;
				ptr[0] = 0;
				ptr[4] = 0;
				ptr[8] = 4;
				ptr[9] = 10;
				ptr[11] = 0;
				ptr[7] = 0x10;
				ptr[6] = 0;
				ptr[10] = 0;
				ptr[12] = -1;
				D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
				D3DDevice* dev = m->GetDevice();
				if (dev != 0) {
					this->vertexBuffer = dev->LockVB(this->vertices, 100, 3, 1, 0, 0);
					if (this->vertexBuffer != 0) {
						VertexElemEntry e;
						e.z1 = 0;
						e.z2 = 0;
						e.stride = GraphicsStructures::GetVertexStride(ptr);
						e.vb = this->vertexBuffer;
						std::vector<void*> vec(0);
						vec.push_back(&e);
						this->drawBatch = dev->CreateBatch(&vec, 5, 4, 0, ptr, 0);
						if (this->drawBatch == 0) {
							return false;
						}
						return true;
					}
				}
			}
		}
	}
	return false;
}

}
