#include "ResourceOwner.h"
#include "ResourceManager.h"

ResourceOwner::ResourceOwner(ResourceType type) : Type(type) {
}

void ResourceOwner::SwapCatalogSource(const std::filesystem::path& folderPath, std::string_view identifier) {
	CatalogFolderPath = folderPath;
	Identifier = identifier;
}

SetBatch<ResourceType> ResourceOwner::GetDependencies(std::string_view name) const {
	// for some reason using {} syntax for initialization makes the data into a list - found that out the hard way
	nlohmann::json data(GetData(name));
	try {
		return GetDependenciesFromJson(data);
	}
	catch (std::runtime_error& e) {
		ThrowError("Error when getting dependencies for {} {}: {}", TypeToString(Type), name, e.what());
	}

	throw std::runtime_error("");
}

bool ResourceOwner::TryLoadMultiple(const std::unordered_set<std::string>& names) {
	bool concern = false;
	for (std::string_view name : names)
		if (TryLoad(name))
			concern = true;

	return concern;
}

bool ResourceOwner::TryUnloadMultiple(const std::unordered_set<std::string>& names) {
	bool concern = false;
	for (std::string_view name : names)
		if (TryUnload(name))
			concern = true;

	return concern;
}

bool ResourceOwner::TryReloadMultiple(const std::unordered_set<std::string>& names, bool allowFirstLoad) {
	bool concern = false;
	for (std::string_view name : names)
		if (TryReload(name, allowFirstLoad))
			concern = true;

	return concern;
}
bool ResourceOwner::TryReloadAll(bool allowFirstLoad) {
	bool firstLoad = false;

	for (std::string_view name : GetLoadedResourceNames())
		if (TryReload(name, allowFirstLoad))
			firstLoad = true;

	return firstLoad;
}

nlohmann::json ResourceOwner::GetDataFromFile(const std::filesystem::path& path) const {
	std::ifstream file(path);
	return nlohmann::json::parse(file, nullptr, true, true);
}

nlohmann::json ResourceOwner::GetData(std::string_view name) const {

	for (const std::filesystem::path& path : std::filesystem::directory_iterator(CatalogFolderPath)) {

		if (path.stem().string() == Identifier) { // e.g. for interfaces, "interfaces"

			if (std::filesystem::is_directory(path)) {

				for (const std::filesystem::path& filePath : std::filesystem::directory_iterator(path)) {
					
					if (std::filesystem::is_regular_file(filePath) && filePath.stem().string() == name)
						return GetDataFromFile(filePath); // file containing one interface
				}
			}
			else if (std::filesystem::is_regular_file(path) && path.extension().string() == ".json") { // file containing multiple resources

				nlohmann::json json = GetDataFromFile(path);

				nlohmann::json::const_iterator it = json.find(name);

				std::cout << "found " << name << std::endl;

				if (it != json.end()) {
					return it.value();
				}
			}
		}
	}

	return nullptr;
}

std::string ResourceOwner::GetSpecificResourceInfo(std::string_view resourceName) const {
	return "Type = " + ResourceManager::GetTypeTranslator().GetName(Type) + ", Name = " + std::string(resourceName);
}

bool ResourceOwner::DependenciesLoaded(std::string_view name) const {
	SetBatch<ResourceType> batch = GetDependencies(name);

	return ResourceManager::ResourceBatchLoaded(batch); // TODO: Test if all dependencies are loaded recursively, not just surface level
}

SetBatch<ResourceType> ResourceOwner::GetDependenciesFromJson(const nlohmann::json& data) const {
	return SetBatch<ResourceType>{};
}

std::string ResourceOwner::TypeToString(ResourceType type) {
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
