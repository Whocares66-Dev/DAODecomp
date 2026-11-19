// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int mode);

// FUNCTION: 0x00A27970
void __cdecl SoftwareResample(void *dst, int dstWidth, int dstHeight, int dstPitch, void *src, int srcWidth, int srcHeight, int srcPitch, int bytesPerPixel)
{
	switch (bytesPerPixel) {
	case 1:
		ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 3);
		return;
	case 3:
		ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 2);
		return;
	case 4:
		ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 1);
		return;
	}
}
