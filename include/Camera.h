#pragma once
namespace EC { class ChunkManager; }
// The camera code's free functions (namespace Camera, beside Camera::VectorEase).

class CameraControllerExplore;

namespace Camera
{
EC::ChunkManager *__fastcall GetCurrentAreaChunkManager(
    CameraControllerExplore *controller); // 0x0076F720: the current area's chunk manager, or null
} // namespace Camera
