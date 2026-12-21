#pragma once

#include "SetBatch.h"
#include "Texture.h"
#include "Model.h"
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

	std::optional<SetBatch<ResourceType>> GetDependencies(std::string_view name) const;

	bool TryLoadMultiple(const std::unordered_set<std::string>& names);
	bool TryUnloadMultiple(const std::unordered_set<std::string>& names);
	bool TryReloadMultiple(const std::unordered_set<std::string>& names, bool allowFirstLoad = true);

	virtual bool TryLoad(std::string_view name) = 0;
	virtual bool TryUnload(std::string_view name) = 0;
	virtual bool TryReload(std::string_view name, bool allowFirstLoad) = 0;

	virtual bool TryUnloadAll() = 0;

	virtual bool TryReloadAll(bool allowFirstLoad) {
		bool firstLoad = false;

		for (std::string_view name : GetResourceNames())
			if (TryReload(name, allowFirstLoad))
				firstLoad = true;

		return firstLoad;
	}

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
	void ThrowInvalidError(const std::string& templateMessage, Args... args) {
		//throw std::runtime_error(std::format(templateMessage, args));
	}

	virtual std::unordered_set<std::string> GetResourceNames() const = 0;

};