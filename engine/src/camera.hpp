// camera.hpp

#pragma once

#include "math.hpp"
#include "object.hpp"
#include "gpu_buffer.hpp"
#include "math.hpp"
#include "types.hpp"

namespace triton
{
    class XRenderPassGeometry;

    struct SCameraGPULayout final
    {
        cVector4 left_plane = cVector4(0.0f);
        cVector4 right_plane = cVector4(0.0f);
        cVector4 bottom_plane = cVector4(0.0f);
        cVector4 top_plane = cVector4(0.0f);
        cVector4 near_plane = cVector4(0.0f);
        cVector4 far_plane = cVector4(0.0f);
    };

    class XCamera : public iObject
    {
        TRITON_OBJECT(XCamera)

        types::f32 _fov = 0.0f;
        types::f32 _zNear = 0.0f;
        types::f32 _zFar = 0.0f;
        cVector3 _eulerAngles = cVector3(0.0f);
        cVector3 _worldPosition = cVector3(0.0f);
        cVector3 _worldDirection = cVector3(0.0f);
        cMatrix4 _viewMatrix = cMatrix4(1.0f);
        cMatrix4 _projectionMatrix = cMatrix4(1.0f);
        cMatrix4 _viewProjectionMatrix = cMatrix4(1.0f);
        cVector2 _previousCursorPosition = cVector2(0.0f);
        cVector2 _cursorPosition = cVector2(0.0f);
        GPUBufferStagingIndex _buffer_index;

    public:
        explicit XCamera(
            const SMemAlloc& mem_alloc,
            cContext* context,
            types::f32 fov,
            types::f32 zNear,
            types::f32 zFar
        );

        ~XCamera() override;

        void Bind(XRenderPassGeometry* pass);

        void Update(
            const cVector2& mouseDelta,
            types::usize screenWidth,
            types::usize screenHeight,
            types::f32 mouseSensitivity
        );

        void AddEuler(CMath::EEulerAngle angle, types::f32 value);

        void Move(types::f32 value);

        void Strafe(types::f32 value);

        void Lift(types::f32 value);

        void CalculateFrustum();

        inline const cVector3& GetWorldPosition() const { return _worldPosition; }

        inline const cMatrix4& GetViewProjectionMatrix() const { return _viewProjectionMatrix; }

        inline void SetEulerAngles(const cVector3& eulerAngles) { _eulerAngles = eulerAngles; }

        inline void SetWorldPosition(const cVector3& worldPosition) { _worldPosition = worldPosition; }

        inline GPUBufferStagingIndex GetBufferIndex() const
        {
            return _buffer_index;
        }
    };
}