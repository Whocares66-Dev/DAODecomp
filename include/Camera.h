#pragma once
// The camera code's free functions (namespace Camera, beside Camera::VectorEase).

class CameraControllerExplore;

namespace Camera
{
void *__fastcall GetCurrentAreaChunkManager(
    CameraControllerExplore *controller); // 0x0076F720: the current area's chunk manager, or null
} // namespace Camera
