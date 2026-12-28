#include "NamedSystemManager.h"

NamedSystemManager::NamedSystemManager() {

}

SystemTypes::EntityID NamedSystemManager::AddEntity(const std::string& entityName) {
    // TODO: Error checking
    SystemTypes::EntityID thisID{SystemManager::AddEntity()};
    EntityNameMapping[entityName] = thisID;
    return thisID;
}

void NamedSystemManager::RemoveEntity(const std::string& entityName) {
    SystemManager::RemoveEntity(EntityNameMapping.at(entityName));
    EntityNameMapping.erase(entityName);
}