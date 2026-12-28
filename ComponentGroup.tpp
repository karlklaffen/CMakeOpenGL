#pragma once

#include <format>

template<typename T> requires SystemTypes::IsComponent<T>
T& ComponentGroup<T>::GetComponent(SystemTypes::EntityID entityID) {
	return Components.at(EntityMappings.at(entityID));
}

template<typename T> requires SystemTypes::IsComponent<T>
std::vector<T>& ComponentGroup<T>::GetAllComponents() {
	return Components;
}

template<typename T> requires SystemTypes::IsComponent<T>
const T& ComponentGroup<T>::GetComponent(SystemTypes::EntityID entityID) const {
	return Components.at(EntityMappings.at(entityID));
}

template<typename T> requires SystemTypes::IsComponent<T>
const std::vector<T>& ComponentGroup<T>::GetAllComponents() const {
	return Components;
}

template<typename T> requires SystemTypes::IsComponent<T>
template<typename... Args>
void ComponentGroup<T>::AddComponentToEntity(SystemTypes::EntityID entityID, Args&&... args) {
	if (EntityMappings.contains(entityID))
		throw std::runtime_error(std::format("Component already on entity with id {}", entityID));

	EntityMappings.insert({ entityID, Components.size() });
	Components.emplace_back(std::forward<Args>(args)...);
}

template<typename T> requires SystemTypes::IsComponent<T>
void ComponentGroup<T>::DeleteComponentOfEntity(SystemTypes::EntityID entityID) {

	// replaces to-be-deleted entity's data with that of last entity in the vector

	auto it{ EntityMappings.find(entityID) };

	if (it == EntityMappings.end())
		throw std::runtime_error(std::format("Entity ID {} not found in mapping", entityID));

	size_t indexOfDeletedEntity{ it->second };
	size_t indexOfEntityToMove{ Components.size() - 1 };

	SystemTypes::EntityID idOfEntityToMove{ GetEntityIDFromCompIndex(indexOfEntityToMove) };

	Components.at(indexOfDeletedEntity) = std::move(Components.at(indexOfEntityToMove));
	EntityMappings.at(idOfEntityToMove) = indexOfDeletedEntity;

	Components.pop_back();
	EntityMappings.erase(entityID);
}

template<typename T> requires SystemTypes::IsComponent<T>
SystemTypes::EntityID ComponentGroup<T>::GetEntityIDFromCompIndex(size_t targetIndex) {
	for (const auto& [entityID, index] : EntityMappings)
		if (index == targetIndex)
			return entityID;

	throw std::runtime_error(std::format("Target index {} not found", targetIndex));
}

template<typename T> requires SystemTypes::IsComponent<T>
bool ComponentGroup<T>::IsOnEntity(SystemTypes::EntityID entityID) const {
	return EntityMappings.contains(entityID);
}

template<typename T> requires SystemTypes::IsComponent<T>
SystemTypes::EntityID ComponentGroup<T>::GetEntityID(const T& comp) const {

	for (const auto& [entityID, offset] : EntityMappings) {
		if (Utils::AreSameObject(Components.at(offset), comp))
			return entityID;
	}

	throw std::runtime_error("not found");
}

template<typename T> requires SystemTypes::IsComponent<T>
ComponentGroup<T>& ComponentGroup<T>::CastFromBase(ComponentGroupBase& base) {
	return *dynamic_cast<ComponentGroup<T>*>(&base);
}