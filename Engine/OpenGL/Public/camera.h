#pragma once

#include "Vector4.h"
#include "transform.h"
#include <Matrix4.h>

#define GLFW_INCLUDE_NONE
#include "../glfw-3.4.bin.WIN64/include/GLFW/glfw3.h"

using namespace Bwt::Core::Maths;

namespace Bwt
{
namespace LowRenderer
{
class Camera
{
  private:
	Matrix4 viewMatrix;
	Matrix4 projection;
	Matrix4 vpMatrix;

	void Update();
	void SoftUpdate();

  public:
	Bwt::Physics::Transform   transform;
	Bwt::Core::Maths::Vector3 center = {0.f, 0.f, 0.f};

	float speed         = 0.1f;
	float speedRotation = 0.1f;

	Camera();
	Camera(Bwt::Core::Maths::Vector3 position, Matrix4 projection);
	~Camera();

	void    SetProjectionMatrix(const Matrix4 &proj);
	Matrix4 GetVPMatrix(bool b);
	void    Move(Bwt::Core::Maths::Vector3 motion);
	void    Rotate(const Bwt::Core::Maths::Vector3 &rotation);

	Matrix4 LookAt(const Bwt::Core::Maths::Vector3 &eye,
	               const Bwt::Core::Maths::Vector3 &center, const Bwt::Core::Maths::Vector3 &Up);
};
}        // namespace LowRenderer
}        // namespace Bwt