#include "SystemManager.h"

SystemManager::SystemManager() : NextEntityID{ 0 }, NextCompID{ 0 } {
	RegisterComponent<Transform3D>();
	RegisterComponent<Camera>();
	RegisterComponent<ModelRenderer>();
	RegisterComponent<PointLight>();
}

SystemTypes::EntityID SystemManager::AddEntity() {
    EntityIDs.insert(NextEntityID);
    return NextEntityID++;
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