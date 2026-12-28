#include "TinyModel.h"

TinyModel::TinyModel(std::filesystem::path dir) /* : Resource(ResourceType::MODEL, "TinyModel (Directory = " + dir.string())*/ {
	tinygltf::TinyGLTF gltf;
	tinygltf::Model model;
	std::string error;
	std::string warning;

	bool read = false;

	for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(dir)) {
		std::filesystem::path p = entry.path();
		if (p.extension() == ".gltf") {
			gltf.LoadASCIIFromFile(&model, &error, &warning, p.string());
			read = true;
			break;
		}
	}

	if (!read) {
		std::cout << "TinyGLTF Error: Couldn't find GLTF file in directory (" << dir << ")" << std::endl;
	}

	if (!error.empty()) {
		std::cout << "TinyGLTF Error: " << error << std::endl;
	}

	if (!warning.empty()) {
		std::cout << "TinyGLTF Warning: " << warning << std::endl;
	}

	std::unordered_map<unsigned int, unsigned int> filterMap = { {TINYGLTF_TEXTURE_FILTER_LINEAR, GL_LINEAR},
		{TINYGLTF_TEXTURE_FILTER_LINEAR_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR},
		{TINYGLTF_TEXTURE_FILTER_LINEAR_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },
		{TINYGLTF_TEXTURE_FILTER_NEAREST, GL_NEAREST},
		{TINYGLTF_TEXTURE_FILTER_NEAREST_MIPMAP_LINEAR, GL_NEAREST_MIPMAP_LINEAR},
		{TINYGLTF_TEXTURE_FILTER_NEAREST_MIPMAP_NEAREST, GL_NEAREST_MIPMAP_NEAREST} };

	//Textures.reserve(model.textures.size()); // reserve to avoid moving texture when

	Textures.reserve(model.textures.size());

	for (const tinygltf::Texture& tex : model.textures) {
		const tinygltf::Sampler& sampler = model.samplers.at(tex.sampler);
		//std::cout << "Model texture: " << (dir / model.images.at(tex.source).uri) << std::endl;

		// don't flip textures
		Textures.emplace_back(dir / model.images.at(tex.source).uri, filterMap.at(sampler.minFilter), filterMap.at(sampler.magFilter), true, false); // textures are causing extreme memory consumption, downscale them (maybe, not actually sure if textures)
	}

	for (const tinygltf::Scene& scene : model.scenes) {

		for (unsigned int nodeIndex : scene.nodes) {

			const tinygltf::Node& node = model.nodes.at(nodeIndex);
			const tinygltf::Mesh& mesh = model.meshes.at(node.mesh);

			Meshes.reserve(mesh.primitives.size());

			for (const tinygltf::Primitive& prim : mesh.primitives) {

				std::vector<glm::vec3> positions = GetMeshSubData<glm::vec3>(model, prim.attributes.at("POSITION"));
				std::vector<glm::vec3> normals = GetMeshSubData<glm::vec3>(model, prim.attributes.at("NORMAL"));
				std::vector<glm::vec4> tangents = GetMeshSubData<glm::vec4>(model, prim.attributes.at("TANGENT"));
				std::vector<glm::vec2> texCoords = GetMeshSubData<glm::vec2>(model, prim.attributes.at("TEXCOORD_0"));

				std::vector<unsigned int> indices = GetMeshSubData<unsigned short, unsigned int>(model, prim.indices);

				if (!(positions.size() == normals.size() && normals.size() == texCoords.size() && texCoords.size() == tangents.size())) {
					std::cout << "Possible GLTF Error: Variable size of vertex attributes" << std::endl;
				}

				std::vector<TinyVertex> vertices(positions.size());

				for (unsigned int i = 0; i < positions.size(); i++) {
					vertices[i] = { positions.at(i), normals.at(i), tangents.at(i), texCoords.at(i) };
				}

				const tinygltf::Material& mat = model.materials.at(prim.material);

				unsigned int normalTexIndex = mat.normalTexture.index;
				unsigned int albedoTexIndex = mat.pbrMetallicRoughness.baseColorTexture.index;
				unsigned int armTexIndex = mat.pbrMetallicRoughness.metallicRoughnessTexture.index;

				Meshes.emplace_back(vertices, indices, normalTexIndex, albedoTexIndex, armTexIndex);
			}
		}
	}

	glGenBuffers(1, &MatVBO);
}

void TinyModel::SetMatsForRender(const std::vector<glm::mat4>& mats) {

	std::cout << "TinyModel: Setting mats of size " << mats.size() << std::endl;

	glBindBuffer(GL_ARRAY_BUFFER, MatVBO);
	glBufferData(GL_ARRAY_BUFFER, mats.size() * sizeof(glm::mat4), mats.data(), GL_STATIC_DRAW);

	// model matrices for instancing
	std::size_t vec4Size = sizeof(glm::vec4);
	GLsizei mat4Size = 4 * vec4Size;

	for (TinyMesh& mesh : Meshes) {

		glBindVertexArray(mesh.GetVAO());

		glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, mat4Size, (void*)0);

		glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, mat4Size, (void*)(1 * vec4Size));

		glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, mat4Size, (void*)(2 * vec4Size));

		glVertexAttribPointer(7, 4, GL_FLOAT, GL_FALSE, mat4Size, (void*)(3 * vec4Size));

		glEnableVertexAttribArray(4);
		glEnableVertexAttribArray(5);
		glEnableVertexAttribArray(6);
		glEnableVertexAttribArray(7);

		glVertexAttribDivisor(4, 1);
		glVertexAttribDivisor(5, 1);
		glVertexAttribDivisor(6, 1);
		glVertexAttribDivisor(7, 1);

		glBindVertexArray(0);
	}
}

const std::vector<TinyMesh>& TinyModel::GetMeshes() const {
	return Meshes;
}

const std::vector<Texture>& TinyModel::GetTextures() const {
	return Textures;
}

TinyModel::~TinyModel() {

	if (IsDeprecated())
		return;

	glDeleteBuffers(1, &MatVBO);
}