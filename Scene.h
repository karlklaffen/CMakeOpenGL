#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include <vector>
#include <unordered_map>
#include <filesystem>
#include <array>
#include <algorithm>
#include <optional>

#include <glm/glm.hpp>
#include <glm/gtx/intersect.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Lights.h"
#include "Cubemap.h"
#include "NotCopyable.h"
#include "NamedSystemManager.h"
#include "Transform.h"

class Scene : public NotCopyable {

public:

	enum class LightingType {
		BLINN_PHONG,
		PBR
	};

	struct MeshPick {
		std::string Name;
		unsigned int MeshIndex;
	};

	struct SceneObject {
		std::string ModelName;
		glm::mat4 Transform;
	};

	Scene(LightingType lighting, bool fog, glm::vec3 background, NamedSystemManager&& manager, const std::vector<std::string>& skyboxes);

	//void AddObject(SceneOb)

	// send mat data to model resources
	void PrepareModelMats() const;
	void Resize(unsigned int w, unsigned int h);

	// Camera& GetActiveCamera();
	// const Camera& GetActiveCamera() const;

	Camera& GetCamera(const std::string& entityName);
	const Camera& GetCamera(const std::string& entityName) const;

	std::vector<Camera>& GetAllCameras();
	const std::vector<Camera>& GetAllCameras() const;

	std::vector<Camera*> GetActiveCameras();
	std::vector<const Camera*> GetActiveCameras() const;

	std::vector<PointLight>& GetPointLights();
	const std::vector<PointLight>& GetPointLights() const;

	LightingType GetLightingType() const;

	bool HasFog() const;
	glm::vec3 GetBackgroundColor() const;

	const std::vector<std::string>& GetSkyboxNames() const;
	unsigned int GetSkyboxIndex() const;

	std::optional<MeshPick> TryMousePick(glm::vec3 pos, glm::vec3 dir) const;

	void MoveCameraBasedOnCursor(const std::string& cameraName, double xOffset, double yOffset);

	std::unordered_map<std::string, std::vector<glm::mat4>> GetInstancedModelMats() const;

	const NamedSystemManager& GetManager() const;
	NamedSystemManager& GetManager();

	Scene(Scene&&) = default;

private:

	LightingType LightingMethod;

	std::optional<SystemTypes::EntityID> CurrentCameraID;

	std::vector<std::string> SkyboxNames;
	unsigned int SkyboxIndex;

	// std::unordered_map<std::string, SceneObject> Objects;
	// std::unordered_set<std::string> OutlinedObjectNames;

	// std::vector<PointLight> PointLights;

	bool Fog;
	glm::vec3 BackgroundColor; // fog color

	NamedSystemManager Manager;
};

