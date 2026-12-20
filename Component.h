#include "glm/glm.hpp"
#include "json.hpp"

#include <set>
#include <typeinfo>

class Component {

public:

    Component() {
        
    }
};

class Transform3D : public Component {

public:

    Transform3D(glm::vec3 _translation, glm::quat _rotation, glm::vec3 _scale)
        : Translation{ _translation }, Rotation{ _rotation }, Scale{ _scale } {

    }

    Transform3D(const nlohmann::json& json) {

    }

    // do we need rot angle?
    Transform3D(glm::vec3 _translation, glm::vec3 _eulerAngles, glm::vec3 _scale)
        : Translation{ _translation }, Rotation{_eulerAngles}, Scale{_scale} {

    }

    Transform3D(glm::vec3 _translation, glm::vec3 rotateAxis, float rotateAngle, glm::vec3 _scale)
        : Translation{ _translation }, Rotation{ glm::angleAxis(rotateAngle, glm::normalize(rotateAxis))}, Scale{_scale} {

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

private:

    glm::vec3 Translation;
    glm::quat Rotation; // quaternion
    glm::vec3 Scale;
};

class Camera : public Component {

public:

    Camera(Transform3D* _transform, float _zoom, float _near = 0.01f, float _far = 100.0f, float _aspect = 1.0f)
        : Transform{ _transform }, Zoom{ _zoom }, Near{ _near }, Far{ _far }, Aspect{ _aspect } {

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

    Transform3D& GetTransform() const {
        return *Transform;
    }

private:

    Transform3D* Transform;

    float Zoom;
    float Near;
    float Far;
    float Aspect;
};

class ModelRenderer : public Component {

public:

    ModelRenderer(const std::string& modelSource) : ModelSource{ modelSource } {

    }

    std::string GetModelSource() {
        return ModelSource;
    }

private:

    std::string ModelSource;
};