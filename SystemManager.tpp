#pragma once

template<typename T> requires SystemTypes::IsComponent<T>
void SystemManager::RegisterComponent() {
	T::Register(NextCompID);
	AddComponentGroup<T>();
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
void SystemManager::AddComponentGroup() {
	ComponentGroups.insert(std::make_pair(GetComponentID<T>(), std::make_unique<ComponentGroup<T>>()));
}

template<typename T> requires SystemTypes::IsComponent<T>
ComponentGroup<T>& SystemManager::GetComponentGroup() {
	SystemTypes::ComponentID compID{ GetComponentID<T>() };

	auto it{ ComponentGroups.find(compID) };

	if (it == ComponentGroups.end()) {
		Utils::ThrowFormattedError("Could not find component group with id {}", compID);
	}

	return ComponentGroup<T>::CastFromBase(*it->second.get());
}

template<typename T> requires SystemTypes::IsComponent<T>
const ComponentGroup<T>& SystemManager::GetComponentGroup() const {
	SystemTypes::ComponentID compID{ GetComponentID<T>() };

	auto it{ ComponentGroups.find(compID) };

	if (it == ComponentGroups.end()) {
		Utils::ThrowFormattedError("Could not find component group with id {}", compID);
	}

	return ComponentGroup<T>::CastFromBase(*it->second.get());
}

template<typename T, typename... Args> requires SystemTypes::IsComponent<T>
void SystemManager::AddComponent(SystemTypes::EntityID id, Args&&... args) {
	ValidateHasReqs<T>(id);
	GetComponentGroup<T>().AddComponentToEntity(id, std::forward<Args>(args)...);
}

template<typename T> requires SystemTypes::IsComponent<T>
void SystemManager::RemoveComponent(SystemTypes::EntityID id) {
	GetComponentGroup<T>().DeleteComponentOfEntity(id);
}

template<typename T> requires SystemTypes::IsComponent<T>
bool SystemManager::EntityHasComponent(SystemTypes::EntityID entityID) const {
	return GetComponentGroup<T>().IsOnEntity(entityID);
}

template<typename T> requires SystemTypes::IsComponent<T>
SystemTypes::EntityID SystemManager::GetEntityIDFromComponent(const T& comp) const {
	return GetComponentGroup<T>().GetEntityID(comp);
}

template<typename T, typename O> requires SystemTypes::IsComponent<T> && SystemTypes::IsComponent<O>
const T& SystemManager::GetSiblingComponent(const O& comp) const {
	return GetComponent<T>(GetEntityIDFromComponent(comp));
}

template<typename T, typename O> requires SystemTypes::IsComponent<T> && SystemTypes::IsComponent<O>
T& SystemManager::GetSiblingComponent(const O& comp) {
	return GetComponent<T>(GetEntityIDFromComponent(comp));
}

template<typename T> requires SystemTypes::IsComponent<T>
void SystemManager::ValidateHasReqs(SystemTypes::EntityID entityID) const {
	auto reqDetails = T::GetReqDetails();

	auto validateHasReq{
		[&]
		<typename R> requires std::is_same_v<std::type_identity<typename R::type>, R>
		(R reqTI) {
			if (!EntityHasComponent<typename R::type>(entityID))
				throw std::runtime_error("Requirements needed"); // TODO: Make this exception better
		}
	};

	std::apply([&]<typename... Ds>(const Ds&... details) {
		(validateHasReq(details), ...);
	}, reqDetails);
}