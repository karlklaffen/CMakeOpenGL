#pragma once

template<typename T>
ResourceHolder<T>::ResourceHolder(ResourceType type) : ResourceOwner(type) {

}

template<typename T>
void ResourceHolder<T>::CreateInLoaded(std::string_view name) {
	nlohmann::json data = GetData(name);

	if (data == nullptr)
		ThrowError("Could not find resource data for {} in file", name);

	if (!DependenciesLoaded(name))
		ThrowError("Dependencies not loaded for {}", name);

	try {
		T resource{ Construct(data) };

		LoadedResources.try_emplace(std::string(name), std::move(resource));
		PrintMessage("{} created", name);
	}
	catch (std::runtime_error& e) {
		ThrowError("Error when constructing {}: {}", std::format("'{}'", name), e.what());
	}
}

template<typename T>
bool ResourceHolder<T>::TryLoad(std::string_view name) {
	auto it = LoadedResources.find(std::string(name));

	PrintMessage("Trying to load {} of type {}", name, TypeToString(Type));

	if (it != LoadedResources.end()) {
		// resource already loaded
		PrintMessage("{} already loaded", name);
		return false;
	}

	CreateInLoaded(name);

	PrintMessage("{} loaded", name);

	return true;
}

template<typename T>
bool ResourceHolder<T>::TryUnload(std::string_view name) {
	auto it = LoadedResources.find(std::string(name));

	if (it == LoadedResources.end())
		return false;

	LoadedResources.erase(it);

	return true;
}

// returns true if first load
template<typename T>
bool ResourceHolder<T>::TryReload(std::string_view name, bool allowFirstLoad) {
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

template<typename T>
bool ResourceHolder<T>::TryUnloadAll() {
	LoadedResources.clear();
	return true;
}

template<typename T>
bool ResourceHolder<T>::IsLoaded(std::string_view name) const {
	return LoadedResources.contains(std::string(name));
}

template<typename T>
const T& ResourceHolder<T>::Get(std::string_view name) const {
	return LoadedResources.at(std::string(name));
}

template<typename T>
T& ResourceHolder<T>::Get(std::string_view name) {
	return LoadedResources.at(std::string(name));
}

template<typename T>
template<typename... Args>
void ResourceHolder<T>::ThrowError(std::string_view msg, Args&&... args) {
	Utils::ThrowFormattedError("Resource Error: {}", Utils::Format(msg, std::forward<Args>(args)...));
}

template<typename T>
template<typename... Args>
void ResourceHolder<T>::PrintMessage(std::string_view msg, Args&&... args) {
	std::cout << "Resource Message: " << Utils::Format(msg, std::forward<Args>(args)...) << std::endl;
}

template<typename T>
std::unordered_set<std::string> ResourceHolder<T>::GetLoadedResourceNames() const {
	std::unordered_set<std::string> names;

	for (const auto& [name, resource] : LoadedResources) {
		names.insert(name);
	}
	return names;
};