#pragma once

#include "ResourceHolder.h"

class TextureOwner : public ResourceHolder<Texture> {

public:
	TextureOwner() : ResourceHolder(ResourceType::TEXTURE) {

	}

protected:
	Texture Construct(const nlohmann::json& data) const override;
};

class ModelOwner : public ResourceHolder<TinyModel> {

public:
	ModelOwner() : ResourceHolder(ResourceType::MODEL) {

	}

protected:
	TinyModel Construct(const nlohmann::json& data) const override;
};

class CubemapOwner : public ResourceHolder<Cubemap> {

public:
	CubemapOwner() : ResourceHolder(ResourceType::CUBEMAP) {

	}

protected:
	Cubemap Construct(const nlohmann::json& data) const override;
};

class FontOwner : public ResourceHolder<Font> {

public:
	FontOwner() : ResourceHolder(ResourceType::FONT) {

	}

protected:
	Font Construct(const nlohmann::json& data) const override;
};

class ShaderOwner : public ResourceHolder<Shader> {

public:
	ShaderOwner() : ResourceHolder(ResourceType::SHADER) {

	}

protected:
	Shader Construct(const nlohmann::json& data) const override;
};

class InterfaceOwner : public ResourceHolder<Interface> {

public:
	InterfaceOwner() : ResourceHolder(ResourceType::INTERFACE) {

	}

protected:
	SetBatch<ResourceType> GetDependenciesFromJson(const nlohmann::json& data) const override;
	Interface Construct(const nlohmann::json& data) const override;

	VertexHelper::PosAnchor GetPosAnchor(const nlohmann::json& parent) const;
};

class SceneOwner : public ResourceHolder<Scene> {

public:
	SceneOwner() : ResourceHolder(ResourceType::SCENE) {

	}

protected:
	SetBatch<ResourceType> GetDependenciesFromJson(const nlohmann::json& data) const override;
	Scene Construct(const nlohmann::json& data) const override;

	static Transform3D ConstructTransform3D(const nlohmann::json& data);
	static Camera ConstructCamera(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager);
	static ModelRenderer ConstructModelRenderer(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager);
	static PointLight ConstructPointLight(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager);

	static void ThrowComponentDependencyNeededError();
};