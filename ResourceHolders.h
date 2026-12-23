#pragma once

#include <optional>
#include "ResourceOwner.h"
#include "Jason.h"

template<typename T>
class ResourceHolder : public ResourceOwner {

	// T must derive from Resource
	static_assert(std::is_base_of_v<NotCopyable, T>);

	void CreateInLoaded(std::string_view name) {
		nlohmann::json data = GetData(name);

		if (data == nullptr)
			ThrowError("Could not find resource data for {} in file", name);

		if (!DependenciesLoaded(name))
			ThrowError("Dependencies not loaded for {}", name);

		T resource{ Construct(data) };

		LoadedResources.try_emplace(std::string(name), std::move(resource));
		PrintMessage("{} created", name);
	}

public:

	ResourceHolder(ResourceType type) : ResourceOwner(type) {

	}

	// tries to load resource from json file
	// returns true if loaded for first time, returns false if already loaded and doesn't need to
	bool TryLoad(std::string_view name) override {
		auto it = LoadedResources.find(std::string(name));

		PrintMessage("Trying to load {}", name);

		if (it != LoadedResources.end()) {
			// resource already loaded
			PrintMessage("{} already loaded", name);
			return false;
		}

		CreateInLoaded(name);

		PrintMessage("{} loaded", name);

		return true;
	}

	bool TryUnload(std::string_view name) override {
		auto it = LoadedResources.find(std::string(name));

		if (it == LoadedResources.end())
			return false;

		LoadedResources.erase(it);

		return true;
	}

	// returns true if first load
	bool TryReload(std::string_view name, bool allowFirstLoad = true) override {
		auto it = LoadedResources.find(std::string(name));

		if (it == LoadedResources.end()) {
			if (!allowFirstLoad)
				ThrowError("{} not yet loaded when attempting reload", name);

			TryLoad(name);
			
			return true;
		}

		LoadedResources.erase(it);

		CreateInLoaded(name);

		return false;
	}

	bool TryUnloadAll() override {
		LoadedResources.clear();

		return true;
	}

	bool IsLoaded(std::string_view name) const override {
		return LoadedResources.contains(std::string(name));
	}

	const T& Get(std::string_view name) const {
		return LoadedResources.at(std::string(name));
	}

	T& Get(std::string_view name) {
		return LoadedResources.at(std::string(name));
	}

protected:
	virtual T Construct(const nlohmann::json& data) const = 0;

	std::unordered_map<std::string, T> LoadedResources;

private:

	template<typename... Args>
	void ThrowError(std::string_view msg, Args&&... args) {
		Utils::ThrowFormattedError("Resource Error: {}", Utils::Format(msg, std::forward<Args>(args)...));
	}

	template<typename... Args>
	void PrintMessage(std::string_view msg, Args&&... args) {
		std::cout << "Resource Message: " << Utils::Format(msg, std::forward<Args>(args)...) << std::endl;
	}

	virtual std::unordered_set<std::string> GetLoadedResourceNames() const override {
		std::unordered_set<std::string> names;

		for (const auto& [name, resource] : LoadedResources)
			names.insert(name);

		return names;
	}

};


class TextureOwner : public ResourceHolder<Texture> {

public:
	TextureOwner() : ResourceHolder(ResourceType::TEXTURE) {

	}

private:
	Texture Construct(const nlohmann::json& data) const override;
};

class ModelOwner : public ResourceHolder<TinyModel> {

public:
	ModelOwner() : ResourceHolder(ResourceType::MODEL) {

	}

private:
	TinyModel Construct(const nlohmann::json& data) const override;
};

class CubemapOwner : public ResourceHolder<Cubemap> {

public:
	CubemapOwner() : ResourceHolder(ResourceType::CUBEMAP) {

	}

private:
	Cubemap Construct(const nlohmann::json& data) const override;
};

class FontOwner : public ResourceHolder<Font> {

public:
	FontOwner() : ResourceHolder(ResourceType::FONT) {

	}

private:
	Font Construct(const nlohmann::json& data) const override;
};

class ShaderOwner : public ResourceHolder<Shader> {

public:
	ShaderOwner() : ResourceHolder(ResourceType::SHADER) {

	}

private:
	Shader Construct(const nlohmann::json& data) const override;
};

class InterfaceOwner : public ResourceHolder<Interface> {

public:
	InterfaceOwner() : ResourceHolder(ResourceType::INTERFACE) {

	}

private:
	SetBatch<ResourceType> GetDependenciesFromJson(const nlohmann::json& data) const override;
	Interface Construct(const nlohmann::json& data) const override;

	VertexHelper::PosAnchor GetPosAnchor(const nlohmann::json& parent) const;
};

class SceneOwner : public ResourceHolder<Scene> {

public:
	SceneOwner() : ResourceHolder(ResourceType::SCENE) {

	}

private:
	SetBatch<ResourceType> GetDependenciesFromJson(const nlohmann::json& data) const override;
	Scene Construct(const nlohmann::json& data) const override;

	Transform3D ConstructTransform3D(const nlohmann::json& data) const;
	Camera ConstructCamera(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager) const;
	ModelRenderer ConstructModelRenderer(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager) const;

	void ThrowComponentDependencyNeededError() const;
};