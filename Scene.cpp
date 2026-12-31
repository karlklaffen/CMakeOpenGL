#include "Scene.h"
#include "ResourceManager.h"

Scene::Scene(LightingType lighting, bool fog, glm::vec3 background, NamedSystemManager&& manager, const std::vector<std::string>& skyboxes)
	: LightingMethod{ lighting }, Manager{ std::move(manager) }, BackgroundColor{ background }, Fog{ fog }, SkyboxNames{ skyboxes }, SkyboxIndex{ 0 } {
	
}

void Scene::PrepareModelMats() const {

	for (const auto& [name, mats] : GetInstancedModelMats()) {
		ResourceManager::GetModels().Get(name).SetMatsForRender(mats);
	}
}

void Scene::Resize(unsigned int w, unsigned int h) {
	for (Camera& cam : GetAllCameras()) {
		cam.SetAspect(w / static_cast<float>(h));
	}
}

Camera& Scene::GetCamera(const std::string& entityName) {
	return Manager.GetComponent<Camera>(entityName);
}

const Camera& Scene::GetCamera(const std::string& entityName) const {
	return Manager.GetComponent<Camera>(entityName);
}

std::vector<Camera>& Scene::GetAllCameras() {
	return Manager.GetAllComponents<Camera>();
}

const std::vector<Camera>& Scene::GetAllCameras() const {
	return Manager.GetAllComponents<Camera>();
}

std::vector<Camera*> Scene::GetActiveCameras() {
	std::vector<Camera*> cameras;

	for (Camera& cam : GetAllCameras())
		if (cam.IsActive())
			cameras.push_back(&cam);

	return cameras;
}

std::vector<const Camera*> Scene::GetActiveCameras() const {
	std::vector<const Camera*> cameras;

	for (const Camera& cam : GetAllCameras())
		if (cam.IsActive())
			cameras.push_back(&cam);

	return cameras;
}

std::vector<PointLight>& Scene::GetPointLights() {
	return Manager.GetAllComponents<PointLight>();
}

const std::vector<PointLight>& Scene::GetPointLights() const {
	return Manager.GetAllComponents<PointLight>();
}

// const std::vector<PointLight>& Scene::GetPointLights() const {
// 	return PointLights;
// }

Scene::LightingType Scene::GetLightingType() const {
	return LightingMethod;
}

bool Scene::HasFog() const {
	return Fog;
}

glm::vec3 Scene::GetBackgroundColor() const {
	return BackgroundColor;
}

const std::vector<std::string>& Scene::GetSkyboxNames() const {
	return SkyboxNames;
}

unsigned int Scene::GetSkyboxIndex() const {
	return SkyboxIndex;
}

// void Scene::SetPointLight(unsigned int i, const PointLight& light) {
// 	PointLights[i] = light;
// }
//
// bool Scene::OutlineObject(std::string_view name) {
//
// 	if (OutlinedObjectNames.contains(std::string(name)))
// 		return true;
//
// 	OutlinedObjectNames.insert(std::string(name));
//
// 	return false;
// }
//
// bool Scene::UnoutlineObject(std::string_view name) {
//
// 	if (!OutlinedObjectNames.contains(std::string(name)))
// 		return true;
//
// 	OutlinedObjectNames.erase(std::string(name));
//
// 	return false;
// }
//
// bool Scene::ToggleObjectOutline(std::string_view name) {
// 	auto it = OutlinedObjectNames.find(std::string(name));
//
// 	if (it == OutlinedObjectNames.end())
// 		OutlinedObjectNames.insert(std::string(name));
// 	else
// 		OutlinedObjectNames.erase(it);
//
// 	return false;
// }
//
// bool Scene::ObjectOutlined(std::string_view name) {
// 	return OutlinedObjectNames.contains(std::string(name));
// }
//
// const std::unordered_set<std::string>& Scene::GetOutlinedObjectNames() const {
// 	return OutlinedObjectNames;
// }

void Scene::MoveCameraBasedOnCursor(const std::string& cameraName, double xOffset, double yOffset) {
	Camera& camera = GetCamera(cameraName);
	Transform3D& transform{ Manager.GetSiblingComponent<Transform3D>(camera) };
	// double newYaw = transform.GetYaw() + xOffset;
	// double newPitch = transform.GetPitch() + yOffset;
	// std::cout << std::format("cur yaw = {}, xOffset = {}, new yaw = {}, float new yaw = {}", transform.GetYaw(), xOffset, newYaw, static_cast<float>(newYaw)) << std::endl;

	// std::cout << newYaw << std::endl;
	//
	// if (newPitch < glm::radians(-90.0f))
	// 	newPitch = glm::radians(-89.99f);
	// else if (newPitch > glm::radians(90.0f))
	// 	newPitch = glm::radians(89.99f);

	transform.AddRotation(glm::vec3{yOffset, -xOffset, 0});
	std::cout << yOffset << std::endl;
	// transform.SetRotation(glm::vec3{newYaw, newPitch, 0});

	std::cout << std::format("yaw = {}, pitch = {}, roll = {}", transform.GetYaw(), transform.GetPitch(), transform.GetRoll());

	// transform.SetYaw(static_cast<float>(newYaw));
	// std::cout << "got yaw = " << transform.GetYaw() << std::endl;
	// transform.SetPitch(static_cast<float>(newPitch));
}

std::unordered_map<std::string, std::vector<glm::mat4>> Scene::GetInstancedModelMats() const {
	std::unordered_map<std::string, std::vector<glm::mat4>> modelMats;

	for (const ModelRenderer& modelRenderer : Manager.GetAllComponents<ModelRenderer>()) {
		std::string source{modelRenderer.GetModelSource()};
		glm::mat4 mat{Manager.GetSiblingComponent<Transform3D>(modelRenderer).GetTransformMat()};

		auto it{modelMats.find(source)};

		if (it == modelMats.end()) {
			modelMats[source] = {mat};
		}
		else {
			it->second.push_back(mat);
		}
	}

	return modelMats;
}

const NamedSystemManager& Scene::GetManager() const {
	return Manager;
}

NamedSystemManager& Scene::GetManager() {
	return Manager;
}

std::optional<Scene::MeshPick> Scene::TryMousePick(glm::vec3 pos, glm::vec3 dir) const {

	float leastDist = -1;

	for (const auto& modelRenderer : Manager.GetAllComponents<ModelRenderer>()) {

		std::string sourceName = modelRenderer.GetModelSource();
		const TinyModel& model = ResourceManager::GetModels().Get(sourceName);
		glm::mat4 transform = Manager.GetSiblingComponent<Transform3D>(modelRenderer).GetTransformMat();

		const std::vector<TinyMesh>& meshes = model.GetMeshes();

		for (unsigned int k = 0; k < meshes.size(); k++) {
			const std::vector<TinyVertex>& vertices = meshes[k].GetVertices();
			const std::vector<unsigned int>& indices = meshes[k].GetIndices();
			for (unsigned int i = 0; i < indices.size(); i += 3) {
				glm::vec3 v0 = transform * glm::vec4(vertices[indices[i]].Pos, 1.0f);
				glm::vec3 v1 = transform * glm::vec4(vertices[indices[i + 1]].Pos, 1.0f);
				glm::vec3 v2 = transform * glm::vec4(vertices[indices[i + 2]].Pos, 1.0f);

				glm::vec2 res;
				float dist;

				if (glm::intersectRayTriangle(pos, dir, v0, v1, v2, res, dist)) {
					if (dist < leastDist || leastDist == -1) {
						leastDist = dist;
						return MeshPick{ sourceName, k };
					}
				}
			}
		}
	}

	return {};
}

//bool Scene::OutlineModel(InstancePick index) {
//	SelectedObjectNames
//}

//bool Scene::UnoutlineModel(InstancePick index) {
//	unsigned int i = GetSelectedModelIndex(index);
//	if (i == SelectedModelIndices.size()) {
//		return true;
//	}
//	SelectedModelIndices.erase(SelectedModelIndices.begin() + i);
//	return false;
//}
//
//bool Scene::ToggleModelOutline(InstancePick index) {
//	unsigned int i = GetSelectedModelIndex(index);
//	if (i == SelectedModelIndices.size()) {
//		SelectedModelIndices.push_back(index);
//		return true;
//	}
//	SelectedModelIndices.erase(SelectedModelIndices.begin() + i);
//	return false;
//}
//
//const std::vector<Scene::InstancePick>& Scene::GetSelectedModelIndices() const {
//	return SelectedModelIndices;
//}
//
//bool Scene::ModelSelected(InstancePick pick) const {
//	return GetSelectedModelIndex(pick) != SelectedModelIndices.size();
//}
//
//unsigned int Scene::GetSelectedModelIndex(InstancePick pick) const {
//	for (unsigned int i = 0; i < SelectedModelIndices.size(); i++) {
//		if (SelectedModelIndices.at(i) == pick)
//			return i;
//	}
//
//	return SelectedModelIndices.size();
//}