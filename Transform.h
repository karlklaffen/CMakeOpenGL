// #pragma once
//
// #include <glm/glm.hpp>
// #include <glm/gtc/quaternion.hpp>
//
// class Transform {
//
// public:
// 	Transform(const glm::vec3& translation, const glm::vec3& eulerRotation, const glm::vec3& scale) : Translation(translation), Rotation(glm::normalize(glm::tquat(eulerRotation))), Scale(scale) {
//
// 	}
//
// 	glm::mat4 GetMatrix() const {
//
// 		glm::mat4 transform(1.0f);
//
// 		transform = glm::translate(transform, Translation);
//
// 		transform *= glm::mat4_cast(Rotation);
//
// 		transform = glm::scale(transform, Scale);
//
// 		return transform;
// 	}
//
// 	glm::vec3 GetPitchYawRoll() const {
// 		return glm::eulerAngles(Rotation);
// 	}
//
// 	glm::vec3 GetForward() const {
// 		glm::vec3 pitchYawRoll = GetPitchYawRoll();
// 		return glm::normalize(glm::vec3(cos(pitchYawRoll.y) * cos(pitchYawRoll.x), sin(pitchYawRoll.x), sin(pitchYawRoll.y) * cos(pitchYawRoll.x)));
// 	}
//
// 	glm::vec3 GetLeft() const {
//
// 	}
//
// private:
//
// 	glm::vec3 Translation;
// 	glm::quat Rotation;
// 	glm::vec3 Scale;
// };