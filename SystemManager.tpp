#pragma once

template<typename T> requires SystemTypes::IsComponent<T>
void SystemManager::RegisterComponent() {
	T::Register(NextCompID);
}

template<typename T> requires SystemTypes::IsComponent<T>
SystemTypes::ComponentID SystemManager::GetComponentID() const {
	return T::GetID();
}

template<typename T> requires SystemTypes::IsComponent<T>
T& SystemManager::GetComponent(SystemTypes::EntityID entityID) {
	return GetComponentGroup<T>().GetComponent(entityID);
}

template<typename T> requires SystemTypes::IsComponent<T>
std::vector<T>& SystemManager::GetAllComponents() {
	return GetComponentGroup<T>().GetAllComponents();
}

template<typename T> requires SystemTypes::IsComponent<T>
const T& SystemManager::GetComponent(SystemTypes::EntityID entityID) const {
	return GetComponentGroup<T>().GetComponent(entityID);
}

template<typename T> requires SystemTypes::IsComponent<T>
const std::vector<T>& SystemManager::GetAllComponents() const {
	return GetComponentGroup<T>().GetAllComponents();
}

template<typename T> requires SystemTypes::IsComponent<T>
ComponentGroup<T>& SystemManager::GetComponentGroup() {
	SystemTypes::ComponentID compID{ GetComponentID<T>() };

	auto it{ ComponentGroups.find(compID) };

	// automatically inserts group if it does not yet exist
	if (it == ComponentGroups.end()) {
		// ComponentGroups.insert(std::make_pair(compID, std::make_unique<ComponentGroup<T>>()));
		it = ComponentGroups.find(compID);
	}

	return ComponentGroup<T>::CastFromBase(*it->second.get());
}

template<typename T> requires SystemTypes::IsComponent<T>
const ComponentGroup<T>& SystemManager::GetComponentGroup() const {
	SystemTypes::ComponentID compID{ GetComponentID<T>() };

	auto it{ ComponentGroups.find(compID) };

	return ComponentGroup<T>::CastFromBase(*it->second.get());
}

template<typename T, typename... Args> requires SystemTypes::IsComponent<T>
void SystemManager::AddComponent(SystemTypes::EntityID id, Args&&... args) {
	GetComponentGroup<T>().AddComponentToEntity(id, std::forward<Args>(args)...);
}

template<typename T> requires SystemTypes::IsComponent<T>
void SystemManager::RemoveComponent(SystemTypes::EntityID id) {
	GetComponentGroup<T>().DeleteComponentOfEntity(id);
}

template<typename T> requires SystemTypes::IsComponent<T>
bool SystemManager::EntityHasComponent(SystemTypes::EntityID entityID) {
	return GetComponentGroup<T>().IsOnEntity(entityID);
}