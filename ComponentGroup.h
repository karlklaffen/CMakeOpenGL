#pragma once

#include "SystemTypes.h"

#include <type_traits>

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

protected:

    SystemTypes::EntityID GetEntityIDFromCompIndex(size_t targetIndex) override;

    std::vector<T> Components;
};

#include "ComponentGroup.tpp"