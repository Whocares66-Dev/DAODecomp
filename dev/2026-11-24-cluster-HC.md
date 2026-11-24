# Cluster HC: renderer/D3D/ECResMan headers

Measured over the union reach of the 21 headers (96 units): master 326/341 MATCH, branch 326/341, nothing lost or worse.

| Header | State | Evidence / blocker |
|---|---|---|
| TexManager/FillTGADataOp.h | done | private `Texture` replaced by Graphics::Texture2D (LockLevel/UnlockLevel = slots 21/22); `class TexManager` became `namespace TexManager` |
| D3DDriver/D3DVertexStreamDriver.h | done | real D3DStateCache.h (forward-declared in the header, included by the .cpp) and Graphics/MemoryFootprintTally.h (`Add((unsigned)buffer, n)`) |
| D3DDriver/D3DIndexStreamDriver.h | done | real MemoryFootprintTally.h |
| D3DDriver/D3DVertexDeclaration.h | done | real D3DStateCache.h (forward-declared), <d3d9.h> |
| Renderer/IPartitionUmbraCommander.h | done | real Graphics/IBaseObject.h (GetFlags slot 41) |
| ECResMan/TaskPool.h, ReadRequestTask.h | left | built on ECDynArray, real Task/Mutex/ECString/ReadRequest (ReadState is ReadRequest; req is the Resource): Release, ReleaseAll, ~TaskPool, Acquire match; Grow (0x004EA080) stays at score 58: the original keeps `count` in a stack slot across the loop, tried raw-pointer loops, slot hoisting, barrier order |
| Renderer/LightState.h (and LightStatePool.h) | left | slots/blocks on ECDynArray compile, but Fill (+2 bytes), ProvideLightProbeIrradiance and LightState_Complete differ: the stand-in's checked `operator[]` specialisation shape is not reproduced by RawFirst() indexing; the Vector4f array in the cpp needs std::vector<Math::Float4> |
| Renderer/ICameraInternal.h, FrameBufferEffects.h, IGenericMeshFrustumCuller.h, CShadowCasterCuller.h, EclipseUmbraCommander.h | left | the camera base Graphics::ICamera (Graphics/ICamera.h, off limits here) names slots 4/5/8.. `Slot4` etc. while ICameraInternal's matched overrides use SetVec120/GetVec120/..., and GetSubmissionQueue returns void* vs int; ICuller.h and IGenericMeshFrustumCuller.h disagree on the virtual signatures and the .cpp files wrap them in `#define ICuller ...` |
| D3DVertexShader.h, D3DPixelShader.h | left | stand-in std::string/wstring, ID3DXBuffer and a Graphics::Shader that is a different class from the real include/Graphics/Shader.h |
| D3DUmbraRenderer.h, RenderCommandProcessorTask.h, FBIBindTarget.h, SubmissionQueueProgram.h | left | not attempted: the .cpp files wrap them in rename #defines (SubmissionQueueProgram.cpp, FBIBindTarget.cpp `#define Graphics GraphicsDevice`) and FBIBindTarget's global RenderTarget is a D3D render target view, not Graphics::RenderTarget |
| D3DDriver/D3DSaveSurfaceTask.h | left | needs ECFileAccess/ImageTextInfo.h, which still defines namespace std::wstring |
