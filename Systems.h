#include "EntityManager.h"
#include "Scene.h"

namespace Systems {
	
	class Renderer {

		EntityManager EM;

	public:

		std::unordered_map<std::string, std::vector<glm::mat4>> GetInstancedModels() const {
			std::unordered_map<std::string, std::vector<glm::mat4>> instancedModels;

			for (const auto& [name, object] : EM.) {

				auto it = instancedModels.find(object.ModelName);

				if (it == instancedModels.end()) {
					instancedModels.try_emplace(object.ModelName, std::vector{ object.Transform });
					std::cout << "NEW: " << object.ModelName << std::endl;
				}
				else
					it->second.push_back(object.Transform);
			}

			std::cout << "found " << instancedModels.size() << std::endl;
			return instancedModels;
		}
	};
}