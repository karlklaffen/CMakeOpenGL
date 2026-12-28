#pragma once

#include <filesystem>

#include "TinyMesh.h"
#include "NotCopyable.h"

#include "tiny_gltf.h"

class TinyModel : public NotCopyable {

public:
    TinyModel(std::filesystem::path dir);

    TinyModel(const TinyModel& original) = default;
    TinyModel(TinyModel&& original) = default;

    const std::vector<TinyMesh>& GetMeshes() const;
    const std::vector<Texture>& GetTextures() const;

    void SetMatsForRender(const std::vector<glm::mat4>& mats); // only sets opengl texture config, not actual variable

    ~TinyModel();

private:

    template<typename T>
    std::vector<T> GetMeshSubData(const tinygltf::Model& model, unsigned int accessorIndex) {
        const tinygltf::Accessor& accessor = model.accessors.at(accessorIndex);
        const tinygltf::BufferView& bufferView = model.bufferViews.at(accessor.bufferView);
        const tinygltf::Buffer& buffer = model.buffers.at(bufferView.buffer);

        std::vector<T> target(accessor.count);

        std::memcpy(&target[0], &buffer.data[bufferView.byteOffset], bufferView.byteLength);

        if (target.empty())
            std::cout << "Possible GLTF Error: Empty list of vertex attributes" << std::endl;

        return target;
    }

    template<typename T, typename U>
    std::vector<U> GetMeshSubData(const tinygltf::Model& model, unsigned int accessorIndex) {

        std::vector<T> data = GetMeshSubData<T>(model, accessorIndex);

        return { data.begin(), data.end() };
    }

    unsigned int MatVBO;

    std::vector<TinyMesh> Meshes;
    std::vector<Texture> Textures;
    //std::vector<glm::mat4> Mats;
};