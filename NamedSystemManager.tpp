#pragma once

template<typename T> requires SystemTypes::IsComponent<T>
T& NamedSystemManager::GetComponent(const std::string& entityName) {
	return SystemManager::GetComponent<T>(EntityNameMapping.at(entityName));
}

template<typename T> requires SystemTypes::IsComponent<T>
const T& NamedSystemManager::GetComponent(const std::string& entityName) const {
	return SystemManager::GetComponent<T>(EntityNameMapping.at(entityName));
}

template<typename T, typename... Args> requires SystemTypes::IsComponent<T>
void NamedSystemManager::AddComponent(const std::string& entityName, Args&&... args) {
	SystemManager::AddComponent<T>(EntityNameMapping.at(entityName), std::forward<Args>(args)...);
}

template<typename T> requires SystemTypes::IsComponent<T>
void NamedSystemManager::RemoveComponent(const std::string& entityName) {
	SystemManager::RemoveComponent<T>(EntityNameMapping.at(entityName));
}

template<typename T> requires SystemTypes::IsComponent<T>
bool NamedSystemManager::EntityHasComponent(const std::string& entityName) {
	return SystemManager::EntityHasComponent<T>(EntityNameMapping.at(entityName));
}