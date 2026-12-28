#pragma once

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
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

    Transform3D(glm::vec3 translation, glm::quat rotation, glm::vec3 scale)
        : Translation{ translation }, Rotation{ rotation }, Scale{ scale } {

    }

    Transform3D(glm::vec3 translation, glm::vec3 rotateAxis, float rotateAngle, glm::vec3 scale)
        : Transform3D{translation, glm::angleAxis(rotateAngle, glm::normalize(rotateAxis)), scale} {

    }

    void SetTranslation(glm::vec3 translation) {
        Translation = translation;
    }

    void SetRotation(glm::quat rotation) {
        Rotation = rotation;
    }

    void SetScale(glm::vec3 scale) {
        Scale = scale;
    }

    void SetYaw(float yaw) {
        float pitch{ glm::pitch(Rotation) };
        float roll{ glm::roll(Rotation) };
        Rotation = glm::quat{ glm::vec3{yaw, pitch, roll} };
    }

    void SetPitch(float pitch) {
        float yaw{ glm::yaw(Rotation) };
        float roll{ glm::roll(Rotation) };
        Rotation = glm::quat{ glm::vec3{yaw, pitch, roll} };
    }

    void SetRoll(float roll) {
        float yaw{ glm::yaw(Rotation) };
        float pitch{ glm::pitch(Rotation) };
        Rotation = glm::quat{ glm::vec3{yaw, pitch, roll} };
    }

    void SetEulerAngles(glm::vec3 eulerAngles) {
        Rotation = glm::quat{ eulerAngles };
    }

    void SetEulerAngles(float yaw, float pitch, float roll) {
        Rotation = glm::quat{ glm::vec3{yaw, pitch, roll } };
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

    glm::vec3 GetEulerAngles() const {
        return glm::eulerAngles(Rotation);
    }

    glm::vec3 GetForward() const {
        float yaw{ GetYaw() };
        float pitch{ GetPitch() };
        return glm::normalize(glm::vec3(cos(yaw) * cos(pitch), sin(pitch), sin(yaw) * cos(pitch)));
    }

    glm::vec3 GetRight() const {
        return glm::normalize(glm::cross(GetForward(), glm::vec3(0.0f, 1.0f, 0.0f)));
    }

    glm::vec3 GetFPSForward() const {
        glm::vec3 forward{ GetForward() };
        return glm::normalize(glm::vec3{ forward.x, 0.0f, forward.z });
    }

    glm::vec3 GetFPSRight() const {
        glm::vec3 right{ GetRight() };
        return glm::normalize(glm::vec3{ right.x, 0.0f, right.z });
    }

    glm::vec3 GetUp() const {
        return glm::vec3{ 0.0f, 1.0f, 0.0f };
    }

    glm::mat4 GetViewMat() const {
        glm::vec3 forward{ GetForward() };
        glm::vec3 up{ GetUp() };
        return glm::lookAt(Translation, Translation + forward, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    glm::mat4 GetTransformMat() const {
        glm::mat4 mat(1.0f);
        mat = glm::scale(mat, Scale);
        mat *= glm::mat4_cast(Rotation);
        mat = glm::translate(mat, Translation);
        return mat;
    }

    void Move(glm::vec3 offset) {
        Translation += offset;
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