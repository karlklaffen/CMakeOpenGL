#pragma once

#include "SetBatch.h"
#include "Texture.h"
#include "TinyModel.h"
#include "Font.h"
#include "Cubemap.h"
#include "Interface.h"
#include "Shader.h"
#include "Scene.h"

#include <string>
#include <vector>
#include <functional>
#include <type_traits>
#include <optional>
#include <iomanip>

enum class ResourceType {
	TEXTURE,
	MODEL,
	CUBEMAP,
	FONT,
	SHADER,
	INTERFACE,
	SCENE
};

class ResourceOwner {

public:
	ResourceOwner(ResourceType type);

	void SwapCatalogSource(const std::filesystem::path& folderPath, std::string_view identifier);

	SetBatch<ResourceType> GetDependencies(std::string_view name) const;

	bool TryLoadMultiple(const std::unordered_set<std::string>& names);
	bool TryUnloadMultiple(const std::unordered_set<std::string>& names);
	bool TryReloadMultiple(const std::unordered_set<std::string>& names, bool allowFirstLoad = true);

	virtual bool TryLoad(std::string_view name) = 0;
	virtual bool TryUnload(std::string_view name) = 0;
	virtual bool TryReload(std::string_view name, bool allowFirstLoad = true) = 0;

	virtual bool TryUnloadAll() = 0;
	bool TryReloadAll(bool allowFirstLoad = true);

	virtual bool IsLoaded(std::string_view name) const = 0;

protected:

	nlohmann::json GetDataFromFile(const std::filesystem::path& path) const;
	nlohmann::json GetData(std::string_view name) const;

	std::string GetSpecificResourceInfo(std::string_view resourceName) const;

	bool DependenciesLoaded(std::string_view name) const;

	virtual SetBatch<ResourceType> GetDependenciesFromJson(const nlohmann::json& data) const;

	std::filesystem::path CatalogFolderPath;
	std::string Identifier;

	ResourceType Type;

	template<typename... Args>
	void ThrowInvalidError(const std::string& templateMessage, Args&&... args) {
		Utils::ThrowFormattedError(templateMessage, std::forward<Args>(args)...);
	}

	virtual std::unordered_set<std::string> GetLoadedResourceNames() const = 0;

	static std::string TypeToString(ResourceType type) {
		switch (type) {
			case ResourceType::TEXTURE:
				return "texture";
			case ResourceType::MODEL:
				return "model";
			case ResourceType::CUBEMAP:
				return "cubemap";
			case ResourceType::FONT:
				return "font";
			case ResourceType::SHADER:
				return "shader";
			case ResourceType::INTERFACE:
				return "interface";
			case ResourceType::SCENE:
				return "scene";
		}

		throw std::runtime_error("Type to string");
	}

};