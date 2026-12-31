#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/euler_angles.hpp"
#include "glm/gtc/quaternion.hpp"
#include "json.hpp"
#include <functional>

#include "SystemTypes.h"

#include <set>
#include <typeinfo>

template<typename T, typename... Reqs>
class Component {

    friend class SystemManager;

    static void Register(SystemTypes::ComponentID& nextID) {
        CompID = nextID++;
        Registered = true;
    }

    static SystemTypes::ComponentID GetID() {
        return CompID;
    }

    static auto GetReqDetails() {
        return std::tuple<std::type_identity<Reqs>...>();
    }

    inline static bool Registered;
    inline static SystemTypes::ComponentID CompID;

public:

    Component() {
        if (!Registered)
            throw std::runtime_error("Component not registered yet");
    }
};

class Transform3D : public Component<Transform3D> {

public:

    // CHEAT SHEET:
    // OpenGL uses right-handed system, meaning, facing forward:
    //
    // DIRECTIONS:
    // +X is to the right
    // +Y is up
    // -Z is into the screen (forward, OpenGL convention)
    //
    // ROTATIONS:
    //
    // Direction of rotation is clockwise facing positive direction of axis
    // (Point thumb in positive direction of axis, way fingers curl is positive direction)
    //
    // Pitch is rotating up/down, therefore around x-axis (positive pitch is up)
    // Yaw is rotating left/right, therefore around y-axis (positive yaw is left)
    // Roll is rotating side-to-side, therefore around z-axis (positive roll is leaning left)
    // Therefore XYZ convention = Pitch, Yaw, Roll

    Transform3D(glm::vec3 translation, glm::quat rotation, glm::vec3 scale)
        : Translation{ translation }, Rotation{ rotation }, Scale{ scale } {
        std::cout << "got firs t yaw = " << glm::yaw(rotation) << std::endl;
    }

    // rotation = yaw pitch roll
    Transform3D(glm::vec3 translation, glm::vec3 rotation, glm::vec3 scale)
        : Transform3D{translation, glm::quat{rotation}, scale} {

    }

    void SetTranslation(glm::vec3 translation) {
        Translation = translation;
    }

    void SetScale(glm::vec3 scale) {
        Scale = scale;
    }

    void AddRotation(glm::vec3 pitchYawRoll) {
        // std::cout << "adding pitch " << pitchYawRoll[1] << std::endl;
        Rotation = Rotation * glm::quat{pitchYawRoll};
    }

    glm::vec3 GetTranslation() const {
        return Translation;
    }

    glm::quat GetRotation() const {
        return Rotation;
    }

    glm::vec3 GetScale() const {
        return Scale;
    }

    float GetYaw() const {
        return glm::yaw(Rotation);
    }

    float GetPitch() const {
        return glm::pitch(Rotation);
    }

    // DONT USE FOR NOW
    float GetRoll() const {
        return glm::roll(Rotation);
    }

    glm::vec3 GetPitchYawRollAngles() const {
        return glm::eulerAngles(Rotation);
    }

    glm::vec3 GetForward() const {
        return Rotation * GetAbsoluteForward();
    }

    glm::vec3 GetRight() const {
        return glm::normalize(glm::cross(GetForward(), GetAbsoluteUp()));
    }

    glm::vec3 GetFPSForward() const {
        glm::vec3 forward{ GetForward() };
        return glm::normalize(glm::vec3{ forward.x, 0.0f, forward.z });
    }

    glm::vec3 GetFPSRight() const {
        glm::vec3 right{ GetRight() };
        return glm::normalize(glm::vec3{ right.x, 0.0f, right.z });
    }

    glm::mat4 GetRotationMat() const {
        return glm::mat4_cast(Rotation);
    }

    glm::mat4 GetViewMat() const {
        glm::vec3 forward{ GetForward() };
        return glm::lookAt(Translation, Translation + forward, GetAbsoluteUp());
    }

    glm::mat4 GetTransformMat() const {
        glm::mat4 mat(1.0f);
        mat = glm::scale(mat, Scale);
        // mat *= glm::yawPitchRoll(Yaw, Pitch, Roll);
        mat *= GetRotationMat();
        mat = glm::translate(mat, Translation);
        return mat;
    }

    void Move(glm::vec3 offset) {
        Translation += offset;
    }

    static glm::vec3 GetAbsoluteUp() {
        return glm::vec3{0, 1, 0};
    }

    static glm::vec3 GetAbsoluteForward() {
        return glm::vec3{0, 0, -1};
    }

private:

    glm::vec3 Translation;
    glm::quat Rotation; // quaternion
    glm::vec3 Scale;
};

class Camera : public Component<Camera, Transform3D> {

public:

    Camera(float _zoom, float _near = 0.01f, float _far = 100.0f, float _aspect = 1.0f, bool active = false)
        : Zoom{ _zoom }, Near{ _near }, Far{ _far }, Aspect{ _aspect }, Active{active} {

    }

    void SetZoom(float zoom) {
        Zoom = zoom;
    }

    void SetNear(float _near) {
        Near = _near;
    }

    void SetFar(float _far) {
        Far = _far;
    }

    void SetAspect(float aspect) {
        Aspect = aspect;
    }

    float GetZoom() const {
        return Zoom;
    }

    float GetNear() const {
        return Near;
    }

    float GetFar() const {
        return Far;
    }

    float GetAspect() const {
        return Aspect;
    }

    glm::mat4 GetProjMat() const {
        return glm::perspective(Zoom, Aspect, Near, Far);
    }

    bool IsActive() const {
        return Active;
    }

    void SetActive(bool active) {
        Active = active;
    }

private:

    float Zoom;
    float Near;
    float Far;
    float Aspect;

    bool Active;
};

class ModelRenderer : public Component<ModelRenderer, Transform3D> {

public:

    ModelRenderer(const std::string& modelSource)
        : ModelSource{ modelSource } {

    }

    std::string GetModelSource() const{
        return ModelSource;
    }

private:

    std::string ModelSource;
};

class PointLight : public Component<PointLight, Transform3D> {
public:

    PointLight(glm::vec3 color)
        : Color{color} {

    }

    glm::vec3 GetColor() const{
        return Color;
    }

private:

    glm::vec3 Color;
};