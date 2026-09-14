//#pragma once
//
//#include <memory>
//#include <vector>
//#include <map>
//#include <unordered_map>
//#include <string>
//#include <string_view>
//#include <unordered_set>
//#include <set>
//#include <queue>
//#include <iostream>
//
//#include "Utils.h"
//
//class ComponentGroupBase {
//
//public:
//
//	ComponentGroupBase() {}
//
//	virtual void TryRemoveEntity(unsigned int id) = 0; // virtual function call is cheaper than dynamic cast, possible for this function
//
//};
//
//template<typename T>
//class ComponentGroup : public ComponentGroupBase {
//
//public:
//	ComponentGroup() {
//
//	}
//
//	void AddEntity(unsigned int id, T& component) {
//		EntityMapping.try_emplace(id, Components.size());
//		Components.push_back(std::move(component));
//	}
//
//	void TryRemoveEntity(unsigned int id) override {
//		std::unordered_map<unsigned int, size_t>::iterator it = EntityMapping.find(id);
//
//		unsigned int index = it->second;
//
//		if (index < Components.size() - 1) {
//			unsigned int lastIndex = Components.size() - 1;
//
//			for (auto& [entityId, pos] : EntityMapping) { // change entity that maps to last component to map to new index to account for smart delete
//				if (pos == lastIndex) {
//					lastIndex = index;
//					break;
//				}
//			}
//
//			std::swap(Components.at(index), Components.at(lastIndex)); // swap component areas
//		}
//
//		Components.pop_back(); // erase garbage end value
//		EntityMapping.erase(it); // erase entity mapping corresponding to this id
//	}
//
//	std::vector<T>& GetComponents() {
//		return Components;
//	}
//
//	T& GetComponent(unsigned int entityId) {
//		return Components.at(EntityMapping.at(entityId));
//	}
//
//	const T& GetComponent(unsigned int entityId) {
//		return Components.at(EntityMapping.at(entityId));
//	}
//
//private:
//
//	std::vector<T> Components;
//	std::unordered_map<unsigned int, size_t> EntityMapping; // entity id to component index
//
//};
//
//struct SystemInfo {
//
//	SystemInfo(const std::unordered_set<unsigned int>& ids) : RequiredComponentIDs(ids) {}
//
//	std::unordered_set<unsigned int> EntityIDs;
//	std::unordered_set<unsigned int> RequiredComponentIDs;
//};
//
//class EntityManager {
//
//protected:
//
//	template<typename T>
//	ComponentGroup<T>& GetComponentGroup(ComponentGroupBase* ptr) {
//		return *dynamic_cast<ComponentGroup<T>*>(ptr);
//	}
//
//	template<typename T>
//	ComponentGroup<T>& GetComponentGroupOfType() {
//		return GetComponentGroup<T>(Components.at(GetComponentID<T>()).get());
//	}
//
//public:
//
//	EntityManager() : NumEntities(0), NumComponents(0), NumSystems(0) {
//
//	}
//
//	template<typename T>
//	unsigned int GetComponentID() {
//		static unsigned int id = NumComponents++;
//		return id;
//	}
//
//	bool EntityExists(unsigned int entityId) {
//		for (const auto& [id, components] : EntityComponentMapping)
//			if (id == entityId)
//				return true;
//		return false;
//	}
//
//	/*unsigned int AddEntity() {
//
//		unsigned int id = 0;
//
//		if (AvailableEntityIDs.empty())
//			id = NumEntities++;
//		else {
//			id = AvailableEntityIDs.front();
//			AvailableEntityIDs.pop();
//		}
//
//		EntityComponentMapping.try_emplace(id, std::unordered_set<unsigned int>{});
//		return id;
//	}*/
//
//	template<typename... T>
//	std::unordered_set<unsigned int> GetComponentIDs() {
//		return { GetComponentID<T>()... };
//	}
//
//	template<typename... T>
//	unsigned int AddEntity(T... components) {
//		unsigned int id = 0;
//
//		if (AvailableEntityIDs.empty())
//			id = NumEntities++;
//		else {
//			id = AvailableEntityIDs.front();
//			AvailableEntityIDs.pop();
//		}
//
//		EntityComponentMapping.try_emplace(id, std::unordered_set<unsigned int>{});
//
//		(AddComponent(id, components), ...); // fold expression to add all components corresponding to types
//
//		return id;
//	}
//
//	void RemoveEntity(unsigned int entityId) {
//		EntityComponentMapping.erase(entityId);
//		AvailableEntityIDs.push(entityId);
//
//		// remove entity from its components
//
//		for (unsigned int compId : EntityComponentMapping.at(entityId)) {
//			Components.at(compId)->TryRemoveEntity(entityId);
//		}
//
//		// see if any entity should be removed from any systems
//
//		for (auto& [id, system] : SystemInfos) {
//			system.EntityIDs.erase(id);
//		}
//	}
//
//	template<typename T>
//	void AddComponentToEntity(unsigned int entityId, T component) {
//		unsigned int compId = GetComponentID<T>();
//		std::unordered_map<unsigned int, std::unique_ptr<ComponentGroupBase>>::iterator it = Components.find(compId);
//
//		// add entity id to component
//
//		if (it == Components.end()) {
//			it = Components.try_emplace(compId, std::make_unique<ComponentGroup<T>>()).first;
//		}
//
//		GetComponentGroup<T>(it->second.get()).AddEntity(entityId, component);
//
//		// add component to entity component map
//		EntityComponentMapping.at(entityId).insert(compId);
//
//		// see if any new systems can take entity
//
//		const std::unordered_set<unsigned int>& components = EntityComponentMapping.at(entityId);
//
//		for (auto& [systemId, system] : SystemInfos) {
//			if (Utils::ContainsContainer(system.RequiredComponentIDs, components)) // good for system
//				system.EntityIDs.insert(entityId);
//		}
//	}
//
//	template<typename T>
//	void RemoveComponentFromEntity(unsigned int entityId) {
//		unsigned int compId = GetComponentID<T>();
//
//		// remove entity id from component
//		Components.at(entityId)->TryRemoveEntity(entityId);
//
//		// remove component from entity component map
//		EntityComponentMapping.at(entityId).erase(compId);
//
//		// see if any systems should remove entity
//
//		const std::unordered_set<unsigned int>& componentIDs = EntityComponentMapping.at(entityId);
//
//		for (auto& [systemId, system] : SystemInfos) {
//			if (!Utils::ContainsContainer(system.RequiredComponentIDs, componentIDs)) // good for system
//				system.EntityIDs.erase(entityId);
//		}
//	}
//
//	template<typename T>
//	std::vector<T>& GetComponentsOfType() {
//		return GetComponentGroupOfType<T>().GetComponents();
//	}
//
//	template<typename T>
//	T& GetComponent(unsigned int entityId) {
//		return GetComponentGroupOfType<T>().GetComponent(entityId);
//	}
//
//	template<typename... D>
//	unsigned int GetSystemID() {
//		static unsigned int id = NumSystems++;
//		return id;
//	}
//
//	template<typename... D>
//	unsigned int AddSystem() {
//
//		unsigned int sysId = GetSystemID<D...>();
//
//		SystemInfo& system = SystemInfos.try_emplace(sysId, GetComponentIDs<D...>()).first->second;
//
//		// try adding entities that correspond to system
//
//		for (const auto& [entityId, components] : EntityComponentMapping) {
//			if (Utils::ContainsContainer(system.RequiredComponentIDs, components)) {// good for system
//				system.EntityIDs.insert(entityId);
//			}
//		}
//
//		return sysId;
//	}
//
//
//	const std::unordered_set<unsigned int>& GetEntityIDsOfSystem(unsigned int sysId) const {
//		return SystemInfos.at(sysId).EntityIDs;
//	}
//
//private:
//
//	unsigned int NumEntities;
//	unsigned int NumComponents;
//	unsigned int NumSystems;
//
//	std::unordered_map<unsigned int, std::unordered_set<unsigned int>> EntityComponentMapping; // entity id to components
//	std::queue<unsigned int> AvailableEntityIDs;
//
//	std::unordered_map<unsigned int, std::unique_ptr<ComponentGroupBase>> Components; // component type id to group of that type
//	std::unordered_map<unsigned int, SystemInfo> SystemInfos;
//};
//
//class NamedEntityManager : public EntityManager {
//
//	unsigned int GetEntityID(std::string_view name) const {
//		return EntityNameMapping.at(std::string(name));
//	}
//
//	unsigned int GetSystemID(std::string_view name) const {
//		return SystemNameMapping.at(std::string(name));
//	}
//
//public:
//
//	template<typename... T>
//	unsigned int AddEntity(std::string_view name, T... comps) {
//		unsigned int id = EntityManager::AddEntity(comps);
//		EntityNameMapping.try_emplace(std::string(name), id);
//		return id;
//	}
//
//	unsigned int RemoveEntity(std::string_view name) {
//		const std::string& str = std::string(name);
//		auto it = EntityNameMapping.find(std::string(name));
//
//		unsigned int id = it->second;
//		EntityManager::RemoveEntity(id);
//		EntityNameMapping.erase(it);
//
//		return id;
//	}
//
//	template<typename T>
//	void AddComponentToEntity(std::string_view entityName, T component) {
//		EntityManager::AddComponentToEntity(GetEntityID(entityName), component);
//	}
//
//	template<typename T>
//	void RemoveComponentFromEntity(std::string_view entityName) {
//		EntityManager::RemoveComponentFromEntity(GetEntityID(entityName));
//	}
//
//	template<typename T>
//	T& GetComponentFromEntity(std::string_view entityName) {
//		return EntityManager::GetComponentFromEntity<T>(GetEntityID(entityName));
//	}
//
//	template<typename T>
//	const T& GetComponentFromEntity(std::string_view entityName) const {
//		return EntityManager::GetComponentFromEntity<T>(GetEntityID(entityName));
//	}
//
//	const std::unordered_set<unsigned int>& GetEntityIDsOfSystem(std::string_view systemName) const {
//		return EntityManager::GetEntityIDsOfSystem(GetSystemID(systemName));
//	}
//
//private:
//	std::unordered_map<std::string, unsigned int> EntityNameMapping;
//	std::unordered_map<std::string, unsigned int> SystemNameMapping;
//
//};
