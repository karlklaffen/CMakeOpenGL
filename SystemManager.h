#pragma once

#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <type_traits>

#include "SystemTypes.h"
#include "Component.h"
#include "ComponentGroup.h"
#include "NotCopyable.h"
#include "Utils.h"

class SystemManager : public NotCopyable {

public:

	SystemManager();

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

	SystemTypes::EntityID AddEntity();

	void RemoveEntity(SystemTypes::EntityID entityID);

	template<typename T> requires SystemTypes::IsComponent<T>
	bool EntityHasComponent(SystemTypes::EntityID entityID) const;

	template<typename T> requires SystemTypes::IsComponent<T>
	SystemTypes::EntityID GetEntityIDFromComponent(const T& comp) const;

	template<typename T, typename O> requires SystemTypes::IsComponent<T> && SystemTypes::IsComponent<O>
	const T& GetSiblingComponent(const O& comp) const;

	template<typename T, typename O> requires SystemTypes::IsComponent<T> && SystemTypes::IsComponent<O>
	T& GetSiblingComponent(const O& comp);

	SystemManager(SystemManager&&) = default;

	~SystemManager() = default;

protected:

	template<typename T> requires SystemTypes::IsComponent<T>
	void RegisterComponent();

	template<typename T> requires SystemTypes::IsComponent<T>
	SystemTypes::ComponentID GetComponentID() const;

	template<typename T> requires SystemTypes::IsComponent<T>
	void AddComponentGroup();

	template<typename T> requires SystemTypes::IsComponent<T>
	ComponentGroup<T>& GetComponentGroup();

	template<typename T> requires SystemTypes::IsComponent<T>
	const ComponentGroup<T>& GetComponentGroup() const;

	template<typename T> requires SystemTypes::IsComponent<T>
	void ValidateHasReqs(SystemTypes::EntityID id) const;

	std::unordered_set<SystemTypes::EntityID> EntityIDs;
	std::unordered_map<SystemTypes::ComponentID, std::unique_ptr<ComponentGroupBase>> ComponentGroups;

	SystemTypes::EntityID NextEntityID;
	SystemTypes::ComponentID NextCompID;
};

#include "SystemManager.tpp"