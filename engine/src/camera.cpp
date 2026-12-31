// camera.cpp

#include "camera.hpp"
#include "context.hpp"
#include "time.hpp"
#include "render_pass.hpp"
#include "thread_guard.hpp"
#include "input_backend.hpp"
#include "render_pass_geometry.hpp"
#include "graphics_buffers.hpp"

using namespace types;

triton::XCamera::XCamera(
    const SMemAlloc& mem_alloc,
    cContext* context,
    f32 fov,
    f32 zNear,
    f32 zFar
) : iObject(mem_alloc, context),
    _fov(fov),
    _zNear(zNear),
    _zFar(zFar)
{
    _buffer_index = CGraphicsBuffers::GetCameraBuffer()->AcquireStagingIndex();
}

triton::XCamera::~XCamera()
{
    CGraphicsBuffers::GetCameraBuffer()->ReleaseStagingIndex(_buffer_index);
}

void triton::XCamera::Bind(XRenderPassGeometry* pass)
{
    CThreadGuard::AssertRender();

    // TODO: [Vulkan backend] This must be done using render command queue on main thread
    // ||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    // VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV
    //IGraphicsBackend* gfxBackend = _context->GetBackend<IGraphicsBackend>();
    //gfxBackend->SetShaderUniform(shader.GetGPUResource(), "viewProjectionMatrix", _viewProjectionMatrix.Get());
}

void triton::XCamera::Update(
    const cVector2& mouseDelta,
    types::usize screenWidth,
    types::usize screenHeight,
    types::f32 mouseSensitivity
)
{
    const XTime* time = _context->GetSubsystem<XTime>();

    const f32 deltaTime = 1.0f; //time->GetDeltaTime();
    if (_eulerAngles.GetX() > CMath::DegreesToRadians(65.0f))
        _eulerAngles.SetX(CMath::DegreesToRadians(65.0f));
    else if (_eulerAngles.GetX() < CMath::DegreesToRadians(-65.0f))
        _eulerAngles.SetX(CMath::DegreesToRadians(-65.0f));
    const cQuaternion quatX = cQuaternion(_eulerAngles.GetX(), cVector3(1.0f, 0.0f, 0.0f));
    const cQuaternion quatY = cQuaternion(_eulerAngles.GetY(), cVector3(0.0f, 1.0f, 0.0f));
    const cQuaternion quatZ = cQuaternion(_eulerAngles.GetZ(), cVector3(0.0f, 0.0f, 1.0f));
    _worldDirection = quatZ * quatY * quatX * cVector3(0.0f, 0.0f, -1.0f);

    _viewMatrix = cMatrix4(_worldPosition, _worldDirection, cVector3(0.0f, 1.0f, 0.0f));
    _projectionMatrix = cMatrix4(_fov, (f32)screenWidth / screenHeight, _zNear, _zFar);
    _viewProjectionMatrix = _projectionMatrix * _viewMatrix;
    AddEuler(CMath::EEulerAngle::PITCH, -mouseDelta.GetY() * mouseSensitivity * deltaTime);
    AddEuler(CMath::EEulerAngle::YAW, -mouseDelta.GetX() * mouseSensitivity * deltaTime);
    
    const f32 camSpeed = 1.0f;
    IInputBackend* ib = _context->GetBackend<IInputBackend>();
    EKeyState ksW = ib->GetKey(EKeyCode::W);
    EKeyState ksS = ib->GetKey(EKeyCode::S);
    EKeyState ksA = ib->GetKey(EKeyCode::A);
    EKeyState ksD = ib->GetKey(EKeyCode::D);
    const f32 forward = ksW == EKeyState::Pressed ? camSpeed * deltaTime : 0.0f;
    const f32 backward = ksS == EKeyState::Pressed ? camSpeed * deltaTime : 0.0f;
    const f32 left = ksA == EKeyState::Pressed ? camSpeed * deltaTime : 0.0f;
    const f32 right = ksD == EKeyState::Pressed ? camSpeed * deltaTime : 0.0f;
    if (forward > 0.0f || backward > 0.0f || left > 0.0f || right > 0.0f)
    {
        Move(forward);
        Move(-backward);
        Strafe(-left);
        Strafe(right);
    }
}

void triton::XCamera::AddEuler(CMath::EEulerAngle angle, f32 value)
{
    value = glm::radians(value);
    if (angle == CMath::EEulerAngle::PITCH)
        _eulerAngles.AddX(value);
    else if (angle == CMath::EEulerAngle::YAW)
        _eulerAngles.AddY(value);
    else if (angle == CMath::EEulerAngle::ROLL)
        _eulerAngles.AddZ(value);
}

void triton::XCamera::Move(f32 value)
{
    _worldPosition = _worldPosition + _worldDirection * value;
}

void triton::XCamera::Strafe(f32 value)
{
    const cVector3 up = cVector3(0.0f, 1.0f, 0.0f);
    const cVector3 right = _worldDirection.Cross(up);
    _worldPosition = _worldPosition + right * value;
}

void triton::XCamera::Lift(f32 value)
{
    const cVector3 up = cVector3(0.0f, 1.0f, 0.0f);
    _worldPosition = _worldPosition + up * value;
}

void triton::XCamera::CalculateFrustum()
{
    const cVector4 r0 = _viewProjectionMatrix.GetRow(0);
    const cVector4 r1 = _viewProjectionMatrix.GetRow(1);
    const cVector4 r2 = _viewProjectionMatrix.GetRow(2);
    const cVector4 r3 = _viewProjectionMatrix.GetRow(3);

    cVector4 left_plane(0.0f);
    left_plane.SetX(r3.GetX() + r0.GetX());
    left_plane.SetY(r3.GetY() + r0.GetY());
    left_plane.SetZ(r3.GetZ() + r0.GetZ());
    left_plane.SetW(r3.GetW() + r0.GetW());

    cVector4 right_plane(0.0f);
    right_plane.SetX(r3.GetX() - r0.GetX());
    right_plane.SetY(r3.GetY() - r0.GetY());
    right_plane.SetZ(r3.GetZ() - r0.GetZ());
    right_plane.SetW(r3.GetW() - r0.GetW());

    cVector4 bottom_plane(0.0f);
    bottom_plane.SetX(r3.GetX() + r1.GetX());
    bottom_plane.SetY(r3.GetY() + r1.GetY());
    bottom_plane.SetZ(r3.GetZ() + r1.GetZ());
    bottom_plane.SetW(r3.GetW() + r1.GetW());

    cVector4 top_plane(0.0f);
    top_plane.SetX(r3.GetX() - r1.GetX());
    top_plane.SetY(r3.GetY() - r1.GetY());
    top_plane.SetZ(r3.GetZ() - r1.GetZ());
    top_plane.SetW(r3.GetW() - r1.GetW());

    cVector4 near_plane(0.0f);
    near_plane.SetX(r2.GetX());
    near_plane.SetY(r2.GetY());
    near_plane.SetZ(r2.GetZ());
    near_plane.SetW(r2.GetW());

    cVector4 far_plane(0.0f);
    far_plane.SetX(r3.GetX() - r2.GetX());
    far_plane.SetY(r3.GetY() - r2.GetY());
    far_plane.SetZ(r3.GetZ() - r2.GetZ());
    far_plane.SetW(r3.GetW() - r2.GetW());

    auto NormalizePlane = [](cVector4& plane) {
        const f32 length = cVector3(
            plane.GetX(),
            plane.GetY(),
            plane.GetZ()
        ).Length();
        plane = cVector4(
            plane.GetX() / length,
            plane.GetY() / length,
            plane.GetZ() / length,
            plane.GetW() / length
        );
    };
    
    NormalizePlane(left_plane);
    NormalizePlane(right_plane);
    NormalizePlane(bottom_plane);
    NormalizePlane(top_plane);
    NormalizePlane(near_plane);
    NormalizePlane(far_plane);

    SCameraGPULayout camera_gpu_layout;
    camera_gpu_layout.left_plane = left_plane;
    camera_gpu_layout.right_plane = right_plane;
    camera_gpu_layout.bottom_plane = bottom_plane;
    camera_gpu_layout.top_plane = top_plane;
    camera_gpu_layout.near_plane = near_plane;
    camera_gpu_layout.far_plane = far_plane;

    CGraphicsBuffers::GetCameraBuffer()->WriteStaging(
        _buffer_index,
        0,
        &camera_gpu_layout,
        sizeof(SCameraGPULayout)
    );
}