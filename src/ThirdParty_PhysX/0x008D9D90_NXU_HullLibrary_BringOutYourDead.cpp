#include <stdlib.h>
#include <string.h>

namespace NXU {
class HullLibrary {
public:
	void BringOutYourDead(const float *verts, unsigned int vcount, float *overts, unsigned int &ocount, unsigned int *indices, unsigned int indexcount);
};
}

// FUNCTION: 0x008D9D90
void NXU::HullLibrary::BringOutYourDead(const float *verts, unsigned int vcount, float *overts, unsigned int &ocount, unsigned int *indices, unsigned int indexcount)
{
	unsigned int *used = (unsigned int *)malloc(sizeof(unsigned int) * vcount);
	memset(used, 0, sizeof(unsigned int) * vcount);

	ocount = 0;

	for (unsigned int i = 0; i < indexcount; i++)
	{
		unsigned int v = indices[i];
		if (used[v])
		{
			indices[i] = used[v] - 1;
		}
		else
		{
			indices[i] = ocount;
			overts[ocount * 3 + 0] = verts[v * 3 + 0];
			overts[ocount * 3 + 1] = verts[v * 3 + 1];
			overts[ocount * 3 + 2] = verts[v * 3 + 2];
			ocount++;
			used[v] = ocount;
		}
	}

	free(used);
}
