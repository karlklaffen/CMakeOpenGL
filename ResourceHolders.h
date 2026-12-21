#pragma once

#include <optional>
#include "ResourceOwner.h"
#include "Jason.h"

template<typename T>
class ResourceHolder : public ResourceOwner {

	// T must derive from Resource
	static_assert(std::is_base_of<NotCopyable, T>::value);

	void Create(std::string_view name) {
		nlohmann::json data = GetData(name);

		if (data == nullptr)
			ThrowError("Could not find resource data for {} in file", name);

		if (!DependenciesLoaded(name))
			ThrowError("Dependencies not loaded for {}", name);

		T resource{ Construct(data) };

		Resources.try_emplace(std::string(name), std::move(resource));
		PrintMessage("{} created", name);
	}

public:

	ResourceHolder(ResourceType type) : ResourceOwner(type) {

	}

	// tries to load resource from json file
	// returns true if loaded for first time, returns false if already loaded and doesn't need to
	bool TryLoad(std::string_view name) override {
		auto it = Resources.find(std::string(name));

		PrintMessage("Trying to load {}", name);

		if (it != Resources.end()) {
			// resource already loaded
			PrintMessage("{} already loaded", name);
			return false;
		}

		Create(name);

		PrintMessage("{} loaded", name);

		return true;
	}

	bool TryUnload(std::string_view name) override {
		auto it = Resources.find(std::string(name));

		if (it == Resources.end())
			return false;

		Resources.erase(it);

		return true;
	}

	// returns true if first load
	bool TryReload(std::string_view name, bool allowFirstLoad = true) override {
		auto it = Resources.find(std::string(name));

		if (it == Resources.end()) {
			if (!allowFirstLoad)
				ThrowError("{} not yet loaded when attempting reload", name);

			TryLoad(name);
			
			return true;
		}

		Resources.erase(it);

		Create(name);

		return false;
	}

	bool TryUnloadAll() override {
		Resources.clear();

		return true;
	}

	bool IsLoaded(std::string_view name) const override {
		return Resources.contains(std::string(name));
	}

	const T& Get(std::string_view name) const {
		return Resources.at(std::string(name));
	}

	T& Get(std::string_view name) {
		return Resources.at(std::string(name));
	}

protected:
	virtual T Construct(const nlohmann::json& data) const = 0;

	std::unordered_map<std::string, T> Resources;

private:

	template<typename... Args>
	void ThrowError(std::string_view msg, Args&&... args) {
		//Utils::ThrowFormattedError("Resource Error: {}", Utils::Format(msg, std::forward<Args>(args)...));
		throw std::runtime_error("");
	}

	template<typename... Args>
	void PrintMessage(std::string_view msg, Args&&... args) {
		//std::cout << "Resource Message: " << Utils::Format(msg, std::forward<Args>(args)...) << std::endl;
		throw std::runtime_error("");
	}

	virtual std::unordered_set<std::string> GetResourceNames() const override {
		std::unordered_set<std::string> names;

		for (const auto& [name, resource] : Resources)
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

	//std::optional<glm::mat4> ConstructTransform(const nlohmann::json& data) const;
	Transform3D ConstructTransform3D(const nlohmann::json& data) const;
	Camera ConstructCamera(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager) const;
	ModelRenderer ConstructModelRenderer(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager) const;

	void ThrowComponentDependencyNeededError() const;
};