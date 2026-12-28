#pragma once

#include "SystemManager.h"

class NamedSystemManager : public SystemManager {

public:

    NamedSystemManager();

    using SystemManager::GetComponent;
    using SystemManager::AddComponent;
    using SystemManager::RemoveComponent;
    using SystemManager::EntityHasComponent;
    using SystemManager::GetEntityIDFromComponent;

    template<typename T> requires SystemTypes::IsComponent<T>
    T& GetComponent(const std::string& entityName);

    template<typename T> requires SystemTypes::IsComponent<T>
    const T& GetComponent(const std::string& entityName) const;

    template<typename T, typename... Args> requires SystemTypes::IsComponent<T>
    void AddComponent(const std::string& entityName, Args&&... args);

    template<typename T> requires SystemTypes::IsComponent<T>
    void RemoveComponent(const std::string& entityName);

    SystemTypes::EntityID AddEntity(const std::string& entityName);

    void RemoveEntity(const std::string& entityName);

    template<typename T> requires SystemTypes::IsComponent<T>
    bool EntityHasComponent(const std::string& entityName);

    NamedSystemManager(NamedSystemManager&&) = default;

    ~NamedSystemManager() = default;

private:

    std::unordered_map<std::string, SystemTypes::EntityID> EntityNameMapping;
};

#include "NamedSystemManager.tpp"