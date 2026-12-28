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

	template<typename... Args>
	void ThrowError(const std::string& templateMessage, Args&&... args) const;

	virtual std::unordered_set<std::string> GetLoadedResourceNames() const = 0;

	static std::string TypeToString(ResourceType type);

	std::filesystem::path CatalogFolderPath;
	std::string Identifier;

	ResourceType Type;
};

#include "ResourceOwner.tpp"