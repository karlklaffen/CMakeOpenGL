#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <type_traits>

#include "System.h"
#include "Component.h"

namespace SystemTypes {

	template<typename T>
	concept IsComponent = std::is_base_of<Component<T>, T>::value;
}

class ComponentGroupBase {

public:

	virtual void DeleteComponentOfEntity(SystemTypes::EntityID entityID) = 0;

protected:

	virtual SystemTypes::EntityID GetEntityIDFromCompIndex(size_t targetIndex) = 0;

	std::unordered_map<SystemTypes::EntityID, size_t> EntityMappings;
};

// TODO: error checking
template<typename T> requires SystemTypes::IsComponent<T>
class ComponentGroup : public ComponentGroupBase {

public:

	T& GetComponent(SystemTypes::EntityID entityID);
	std::vector<T>& GetAllComponents();

	const T& GetComponent(SystemTypes::EntityID entityID) const;
	const std::vector<T>& GetAllComponents() const;

	template<typename... Args>
	void AddComponentToEntity(SystemTypes::EntityID entityID, Args&&... args);

	void DeleteComponentOfEntity(SystemTypes::EntityID entityID) override;

	bool IsOnEntity(SystemTypes::EntityID entityID);

	static ComponentGroup<T>& CastFromBase(ComponentGroupBase& base);

private:

	SystemTypes::EntityID GetEntityIDFromCompIndex(size_t targetIndex);

	std::vector<T> Components;
};

class SystemManager {

public:

	SystemManager();

	template<typename T> requires SystemTypes::IsComponent<T>
	void RegisterComponent();

	template<typename T> requires SystemTypes::IsComponent<T>
	SystemTypes::ComponentID GetComponentID() const;

	template<typename T> requires SystemTypes::IsComponent<T>
	T& GetComponent(SystemTypes::EntityID id);

	template<typename T> requires SystemTypes::IsComponent<T>
	std::vector<T>& GetAllComponents();

	template<typename T> requires SystemTypes::IsComponent<T>
	const T& GetComponent(SystemTypes::EntityID id) const;

	template<typename T> requires SystemTypes::IsComponent<T>
	const std::vector<T>& GetAllComponents() const;

	template<typename T, typename... Args> requires SystemTypes::IsComponent<T>
	void AddComponent(SystemTypes::EntityID id, Args&&... args);

	template<typename T> requires SystemTypes::IsComponent<T>
	void RemoveComponent(SystemTypes::EntityID id);

	SystemTypes::EntityID AddEntity() {
		EntityIDs.insert(NextEntityID);
		return NextEntityID++;
	}

	void RemoveEntity(SystemTypes::EntityID entityID);

	template<typename T> requires SystemTypes::IsComponent<T>
	bool EntityHasComponent(SystemTypes::EntityID entityID);

private:

	template<typename T> requires SystemTypes::IsComponent<T>
	ComponentGroup<T>& GetComponentGroup();

	template<typename T> requires SystemTypes::IsComponent<T>
	const ComponentGroup<T>& GetComponentGroup() const;

	std::unordered_set<SystemTypes::EntityID> EntityIDs;
	std::unordered_map<SystemTypes::ComponentID, std::unique_ptr<ComponentGroupBase>> ComponentGroups;

	SystemTypes::EntityID NextEntityID;
	SystemTypes::ComponentID NextCompID;
};

template<typename T> requires SystemTypes::IsComponent<T>
T& ComponentGroup<T>::GetComponent(SystemTypes::EntityID entityID) {
	return Components.at(entityID);
}

template<typename T> requires SystemTypes::IsComponent<T>
std::vector<T>& ComponentGroup<T>::GetAllComponents() {
	return Components;
}

template<typename T> requires SystemTypes::IsComponent<T>
const T& ComponentGroup<T>::GetComponent(SystemTypes::EntityID entityID) const {
	return Components.at(entityID);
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
	//Components.emplace_back(std::forward<Args>(args)...);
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
bool ComponentGroup<T>::IsOnEntity(SystemTypes::EntityID entityID) {
	return EntityMappings.contains(entityID);
}

template<typename T> requires SystemTypes::IsComponent<T>
ComponentGroup<T>& ComponentGroup<T>::CastFromBase(ComponentGroupBase& base) {
	return *dynamic_cast<ComponentGroup<T>*>(&base);
}

SystemManager::SystemManager() : NextEntityID{ 0 }, NextCompID{ 0 } {
	RegisterComponent<Transform3D>();
	RegisterComponent<Camera>();
	RegisterComponent<ModelRenderer>();
}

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
		ComponentGroups.insert(std::make_pair(compID, std::make_unique<ComponentGroup<T>>()));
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
	//GetComponentGroup<T>().AddComponentToEntity(id, std::forward<Args>(args)...);
}

template<typename T> requires SystemTypes::IsComponent<T>
void SystemManager::RemoveComponent(SystemTypes::EntityID id) {
	GetComponentGroup<T>().DeleteComponentOfEntity(id);
}

void SystemManager::RemoveEntity(SystemTypes::EntityID entityID) {
	for (auto& [compID, cgb] : ComponentGroups) {
		// TODO: Don't use exceptions?

		try {
			cgb.get()->DeleteComponentOfEntity(entityID);
		}
		catch (std::runtime_error& e) {
			continue;
		}
	}

	EntityIDs.erase(entityID);
}

template<typename T> requires SystemTypes::IsComponent<T>
bool SystemManager::EntityHasComponent(SystemTypes::EntityID entityID) {
	return GetComponentGroup<T>().IsOnEntity(entityID);
}