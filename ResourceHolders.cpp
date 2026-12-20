#include "ResourceHolders.h"
#include "ResourceManager.h"

Texture TextureOwner::Construct(const nlohmann::json& data) const {

	std::unordered_map<std::string, unsigned int> minFilterTranslations = {
		{"LINEAR_MIPMAP_LINEAR", GL_LINEAR_MIPMAP_LINEAR},
		{"LINEAR_MIPMAP_NEAREST", GL_LINEAR_MIPMAP_NEAREST},
		{"NEAREST_MIPMAP_NEAREST", GL_NEAREST_MIPMAP_NEAREST},
		{"NEAREST_MIPMAP_LINEAR", GL_NEAREST_MIPMAP_LINEAR},
		{"LINEAR", GL_LINEAR},
		{"NEAREST", GL_NEAREST}
	};

	std::unordered_map<std::string, unsigned int> magFilterTranslations = {
		{"LINEAR", GL_LINEAR},
		{"NEAREST", GL_NEAREST}
	};


	std::string source{ Jason::GetFromField<std::string>(data, "source") };
	/*if (IsInvalidElseAssign<std::string>(data, "source", JsonType::STRING, source))
		return {};*/

	std::filesystem::path path{ ResourceManager::GetResourcePath() / "textures" / source };

	/*nlohmann::json filters = nullptr;
	if (IsInvalidElseAssign(data, "filters", JsonType::OBJECT, filters, true))
		return {};*/

	nlohmann::json filters{ Jason::GetFromFieldOptional<nlohmann::json>(data, "filters", nullptr) };

	unsigned int minFilter = GL_LINEAR_MIPMAP_LINEAR, magFilter = GL_LINEAR;

	if (filters != nullptr) {
		minFilter = Jason::GetFromFieldOptional<uint32_t>(filters, "min", GL_LINEAR_MIPMAP_LINEAR);
		magFilter = Jason::GetFromFieldOptional<uint32_t>(filters, "mag", GL_LINEAR);
	}

	return Texture{ path, minFilter, magFilter };
}

//std::optional<TinyModel> ModelOwner::Construct(const nlohmann::json& data) const {
//	std::string source;
//	if (IsInvalidElseAssign<std::string>(data, "source", JsonType::STRING, source))
//		return {};
//
//	std::filesystem::path path = ResourceManager::GetResourcePath() / "models" / source;
//
//	//Resources.try_emplace(std::string(name), path);
//
//	return TinyModel{ path };
//}

TinyModel ModelOwner::Construct(const nlohmann::json& data) const {

	std::string source{ Jason::GetFromField<std::string>(data, "source") };

	std::filesystem::path path{ ResourceManager::GetResourcePath() / "models" / source };

	return TinyModel{ path };
}

Cubemap CubemapOwner::Construct(const nlohmann::json& data) const {

	std::string textures{ Jason::GetFromField<std::string>(data, "textures") };

	std::filesystem::path path = ResourceManager::GetResourcePath() / "cubemaps" / textures;

	return Cubemap{ path };
}

Font FontOwner::Construct(const nlohmann::json& data) const {

	std::string source;
	unsigned int height;

	if (IsInvalidElseAssign<std::string>(data, "source", JsonType::STRING, source) ||
		IsInvalidElseAssign<unsigned int>(data, "height", JsonType::UNSIGNED_INT, height))
		return {};

	std::filesystem::path path = ResourceManager::GetResourcePath() / "fonts" / source;

	return Font{ path, height };
}

Shader ShaderOwner::Construct(const nlohmann::json& data) const {

	std::string vertex, fragment;

	std::string vertex{ Jason::GetFromField<std::string>(data, "vertex") };
	std::string fragment{ Jason::GetFromField<std::string>(data, "fragment") };

	std::filesystem::path vertexPath = ResourceManager::GetResourcePath() / "shaders" / vertex;
	std::filesystem::path fragmentPath = ResourceManager::GetResourcePath() / "shaders" / fragment;

	return Shader{ vertexPath, fragmentPath };
}

SetBatch<ResourceType> InterfaceOwner::GetDependenciesFromJson(const nlohmann::json& data) const {
	SetBatch<ResourceType> dependencies;

	nlohmann::json textures{ Jason::GetFromFieldOptional<nlohmann::json>(data, "textures", nullptr) };

	if (textures != nullptr) {

		nlohmann::json background{ Jason::GetFromFieldOptional<nlohmann::json>(textures, "background", nullptr) };
		nlohmann::json widget{ Jason::GetFromFieldOptional<nlohmann::json>(textures, "widget", nullptr) };

		if (background != nullptr) {

			std::string bgName{ Jason::GetFromField<std::string>(background, "name") };

			dependencies.TryAdd(ResourceType::TEXTURE, bgName);
		}

		if (widget != nullptr) {

			std::string wgName{ Jason::GetFromField<std::string>(widget, "name") };

			dependencies.TryAdd(ResourceType::TEXTURE, wgName);
		}
	}

	std::vector<nlohmann::json> texts{ Jason::GetVectorFromFieldOptional<nlohmann::json>(data, "texts") };
	std::vector<nlohmann::json> fields{ Jason::GetVectorFromFieldOptional<nlohmann::json>(data, "fields") };

	if (!texts.empty())
		dependencies.TryAdd(ResourceType::SHADER, "TEXT");

	for (const nlohmann::json& text : texts) {

		nlohmann::json parameters{ Jason::GetFromField<nlohmann::json>(text, "parameters") };
		nlohmann::json font{ Jason::GetFromField<nlohmann::json>(text, "font") };

		dependencies.TryAdd(ResourceType::FONT, font);
	}

	if (!fields.empty())
		dependencies.TryAdd(ResourceType::SHADER, "COLOR");

	dependencies.TryAdd(ResourceType::SHADER, "UI");

	return dependencies;
}

Interface InterfaceOwner::Construct(const nlohmann::json& data) const {

	std::unordered_map<std::string, Interface::WidgetState> stateTranslations = {
	{"UNDEFINED", Interface::WidgetState::UNDEFINED},
	{"HOVERED", Interface::WidgetState::HOVERED},
	{"NOT_HOVERED", Interface::WidgetState::NOT_HOVERED},
	{"PRESSED", Interface::WidgetState::PRESSED}
	};

	std::unordered_map<std::string, GLEnums::CursorMode> modeTranslations = {
		{"NORMAL", GLEnums::CursorMode::NORMAL},
		{"HIDDEN", GLEnums::CursorMode::HIDDEN },
		{"DISABLED", GLEnums::CursorMode::DISABLED }
	};

	std::unordered_map<std::string, Interface::TextCursorMode> textCursorModeTranslations = {
		{"BAR", Interface::TextCursorMode::BAR},
		{"OVERLAY", Interface::TextCursorMode::OVERLAY },
		{"UNDERSCORE", Interface::TextCursorMode::UNDERSCORE}
	};

	GLEnums::CursorMode mode{ Jason::GetFromFieldAndMapOptional<std::string>(data, "cursor mode", modeTranslations, GLEnums::CursorMode::DISABLED) };
	nlohmann::json textures{ Jason::GetFromFieldOptional<nlohmann::json>(data, "textures", nullptr) };
	std::vector<nlohmann::json> widgets{ Jason::GetVectorFromField<nlohmann::json>(data, "widgets") };
	std::vector<nlohmann::json> texts{ Jason::GetVectorFromField<nlohmann::json>(data, "texts") };
	std::vector<nlohmann::json> fields{ Jason::GetVectorFromField<nlohmann::json>(data, "fields") };

	nlohmann::json bgTex{ nullptr };
	nlohmann::json wgTex{ nullptr };
	std::string bgTexName{ "" };
	std::string wgTexName{ "" };
	bool warpBg{ false };

	if (textures != nullptr) {

		bgTex = Jason::GetFromFieldOptional<nlohmann::json>(textures, "background", nullptr);
		wgTex = Jason::GetFromFieldOptional<nlohmann::json>(textures, "widget", nullptr);

		if (bgTex != nullptr) {
			bgTexName = Jason::GetFromField<std::string>(bgTex, "name");
			warpBg = Jason::GetFromFieldOptional<bool>(bgTex, "warp", false);
		}

		if (wgTex != nullptr) {
			wgTexName = Jason::GetFromField<std::string>(wgTex, "name");
		}
	}

	std::map<std::string, Interface::Widget> widgetMap;


	for (const nlohmann::json& widget : widgets) {

		std::string widgetName{ Jason::GetFromField<std::string>(widget, "name") };
		nlohmann::json parameters{ Jason::GetFromField<nlohmann::json>(widget, "parameters") };

		std::string function{ Jason::GetFromField<std::string>(parameters, "function") };
		VertexHelper::PosAnchor anchor{ GetPosAnchor(parameters)};
		nlohmann::json transformationJson{ Jason::GetFromField<nlohmann::json>(parameters, "transformation") };
		std::vector<nlohmann::json> textureSourcesJson{ Jason::GetVectorFromFieldOptional<nlohmann::json>(parameters, "texture sources") };
		std::string initialSourceName{ Jason::GetFromFieldOptional<std::string>(parameters, "initial source name", "") };

		int transX{ Jason::GetFromField<int>(transformationJson, "x") };
		int transY{ Jason::GetFromField<int>(transformationJson, "y") };
		uint32_t transWidth{ Jason::GetFromField<uint32_t>(transformationJson, "width") };
		uint32_t transHeight{ Jason::GetFromField<uint32_t>(transformationJson, "height") };

		std::unordered_map<std::string, Utils::Rect> textureSourceMap;

		if (textureSourcesJson != nullptr) {

			for (const nlohmann::json& textureSource : textureSourcesJson) {

				std::string tsName{ Jason::GetFromField<std::string>(textureSource, "name") };
				uint32_t sourceX{ Jason::GetFromField<uint32_t>(textureSource, "x") };
				uint32_t sourceY{ Jason::GetFromField<uint32_t>(textureSource, "y") };
				uint32_t sourceWidth{ Jason::GetFromField<uint32_t>(textureSource, "width") };
				uint32_t sourceHeight{ Jason::GetFromField<uint32_t>(textureSource, "height") };

				Utils::Rect rect{ sourceX, sourceY, sourceWidth, sourceHeight };
				textureSourceMap.try_emplace(tsName, rect);
			}
		}

		// TODO: Figure out what this was about
		//if (initialSourceName != "" && textureSourceMap.empty()) {// ERROR
		//	PrintMessage("ERROR", "Initial source name unknown and source map is empty");
		//	return {};
		//}

		widgetMap.try_emplace(widgetName, function, anchor, transX, transY, transWidth, transHeight, textureSourceMap, initialSourceName);
	}

	std::unordered_map<std::string, Text> textMap;

	for (const nlohmann::json& text : texts) {

		std::string textName{ Jason::GetFromField<std::string>(text, "name") };
		nlohmann::json parameters{ Jason::GetFromField<nlohmann::json>(text, "parameters") };

		std::string font{ Jason::GetFromField<std::string>(parameters, "font") };
		std::string thisString{ Jason::GetFromField<std::string>(parameters, "string") };
		std::array<float, 3> color{ Jason::GetArrayFromFieldOptional<float, 3>(parameters, "color") };
		VertexHelper::PosAnchor anchor{ GetPosAnchor(parameters) };
		std::array<int, 2> pos{ Jason::GetArrayFromField<int, 2>(parameters, "pos") };
		float scale{ Jason::GetFromFieldOptional<float>(parameters, "scale", 1.0f) };
		uint32_t lineSpacing{ Jason::GetFromFieldOptional<uint32_t>(parameters, "line spacing", 10) };
		nlohmann::json bounding{ Jason::GetFromFieldOptional<nlohmann::json>(parameters, "bounding", nullptr) };

		std::optional<uint32_t> width;
		std::optional<uint32_t> height;

		if (bounding != nullptr) {

			nlohmann::json::const_iterator widthIt{ bounding.find("width") };

			if (widthIt != bounding.cend() && widthIt.value() != "AUTO")
				width = Jason::GetFromField<uint32_t>(bounding, "width");

			nlohmann::json::const_iterator heightIt{ bounding.find("height") };

			if (heightIt != bounding.cend() && heightIt.value() != "AUTO")
				height = Jason::GetFromField<uint32_t>(bounding, "height");

		}

		textMap.try_emplace(textName, font, thisString, Utils::ToVec(color), anchor, Utils::ToVec(pos), scale, lineSpacing, width, height);
	}

	std::unordered_map<std::string, Interface::Field> fieldMap;

	for (const nlohmann::json& field : fields) {

		std::string fieldName{ Jason::GetFromField<std::string>(field, "name") };
		nlohmann::json parameters{ Jason::GetFromField<nlohmann::json>(field, "parameters") };

		std::string textRef{ Jason::GetFromField<std::string>(parameters, "reference") };
		nlohmann::json cursor{ Jason::GetFromField<nlohmann::json>(parameters, "cursor") };
		uint32_t maxChars{ Jason::GetFromFieldOptional<uint32_t>(parameters, "max chars", 99999) };
		Interface::TextCursorMode textCursorMode{ Jason::GetFromFieldAndMapOptional<std::string>(parameters, "text cursor mode", textCursorModeTranslations, Interface::TextCursorMode::BAR) };

		bool cursorMovable{ Jason::GetFromFieldOptional<bool>(cursor, "movable", false) };
		float cursorBlinkHoldTime{ Jason::GetFromFieldOptional<float>(cursor, "blink hold time", 0.5f) };

		fieldMap.try_emplace(fieldName, textRef, cursorMovable, cursorBlinkHoldTime, maxChars, textCursorMode);
	}

	std::unordered_map<std::string, Interface::Slider> sliderMap;

	//Resources.try_emplace(std::string(name), mode, bgTexName, wgTexName, widgetMap, textMap, fieldMap, sliderMap);

	return Interface{ mode, bgTexName, warpBg, wgTexName, widgetMap, textMap, fieldMap, sliderMap };
}

SetBatch<ResourceType> SceneOwner::GetDependenciesFromJson(const nlohmann::json& data) const {

	SetBatch<ResourceType> dependencies;

	std::unordered_map<std::string, Scene::LightingType> lightingMap{
		{"BLINN_PHONG", Scene::LightingType::BLINN_PHONG},
		{"PBR", Scene::LightingType::PBR}
	};

	Scene::LightingType lighting{ Jason::GetFromFieldAndMap<std::string>(data, "lighting", lightingMap) };

	switch (lighting) {
	case Scene::LightingType::BLINN_PHONG:
		dependencies.TryAdd(ResourceType::SHADER, "MODEL");
		break;
	case Scene::LightingType::PBR:
		dependencies.TryAdd(ResourceType::SHADER, "PBR");
	}

	std::vector<nlohmann::json> objects{ Jason::GetVectorFromFieldOptional<nlohmann::json>(data, "objects") };
	std::vector<std::string> skyboxRefs{ Jason::GetVectorFromFieldOptional<std::string>(data, "skyboxes") };

	if (!objects.empty())
		dependencies.TryAdd(ResourceType::SHADER, "OUTLINE");

	for (const nlohmann::json& object : objects) {

		std::string modelName{ Jason::GetFromField<std::string>(object, "model") };

		dependencies.TryAdd(ResourceType::MODEL, modelName);
	}

	if (!skyboxRefs.empty())
		dependencies.TryAdd(ResourceType::SHADER, "SKYBOX");

	for (const std::string& skybox : skyboxRefs)
		dependencies.TryAdd(ResourceType::CUBEMAP, skybox);

	return dependencies;
}

VertexHelper::PosAnchor InterfaceOwner::GetPosAnchor(const nlohmann::json& parent) const {

	std::unordered_map<std::string, VertexHelper::PosAnchorDim> anchorXTranslations = {
		{"CENTER", VertexHelper::PosAnchorDim::CENTER },
		{"LEFT", VertexHelper::PosAnchorDim::START},
		{"RIGHT", VertexHelper::PosAnchorDim::END}
	};

	std::unordered_map<std::string, VertexHelper::PosAnchorDim> anchorYTranslations = {
		{"CENTER", VertexHelper::PosAnchorDim::CENTER },
		{"BOTTOM", VertexHelper::PosAnchorDim::START},
		{"TOP", VertexHelper::PosAnchorDim::END}
	};

	nlohmann::json anchorJson{ Jason::GetFromFieldOptional<nlohmann::json>(parent, "anchor", nullptr) };

	VertexHelper::PosAnchorDim anchorX{ VertexHelper::PosAnchorDim::START };
	VertexHelper::PosAnchorDim anchorY{ VertexHelper::PosAnchorDim::START };

	if (anchorJson != nullptr) {
		anchorX = Jason::GetFromFieldAndMapOptional<std::string>(anchorJson, "x", anchorXTranslations, VertexHelper::PosAnchorDim::START);
		anchorY = Jason::GetFromFieldAndMapOptional<std::string>(anchorJson, "y", anchorYTranslations, VertexHelper::PosAnchorDim::START);
	}

	return VertexHelper::PosAnchor{ anchorX, anchorY };
}

Scene SceneOwner::Construct(const nlohmann::json& data) const {
	std::unordered_map<std::string, Scene::LightingType> lightingMap{
		{"BLINN_PHONG", Scene::LightingType::BLINN_PHONG},
		{"PBR", Scene::LightingType::PBR}
	};

	Scene::LightingType lighting{ Jason::GetFromFieldAndMap<std::string>(data, "lighting", lightingMap) };
	bool fog{ Jason::GetFromFieldOptional<bool>(data, "fog", false) };
	std::array<float, 3> background{ Jason::GetArrayFromFieldOptional<float, 3>(data, "background", std::array{1.0f, 1.0f, 1.0f}) };
	std::vector<nlohmann::json> objects{ Jason::GetVectorFromFieldOptional<nlohmann::json>(data, "objects") };
	std::vector<std::string> skyboxes{ Jason::GetVectorFromFieldOptional<std::string>(data, "skyboxes") };

	SystemManager manager{};

	// TODO: Make these also objects in scene and just do good things with integrating this with cameras as well, change json etc.
	for (const nlohmann::json& object : objects) {
		SystemTypes::EntityID thisID{ manager.AddEntity() };

		nlohmann::json::const_iterator transformIt{ object.find("transform") };
		nlohmann::json::const_iterator cameraIt{ object.find("camera") };
		nlohmann::json::const_iterator modelIt{ object.find("model") };

		if (transformIt != object.cend())
			manager.AddComponent<Transform3D>(thisID, ConstructTransform3D(transformIt.value()));

		if (cameraIt != object.cend())
			manager.AddComponent<Camera>(thisID, ConstructCamera(cameraIt.value(), thisID, manager));

		if (modelIt != object.cend())
			manager.AddComponent<ModelRenderer>(thisID, ConstructModelRenderer(cameraIt.value(), thisID, manager));
	}

	return Scene{ lighting, fog, Utils::ToVec(background), manager, skyboxes };
}

Transform3D SceneOwner::ConstructTransform3D(const nlohmann::json& data) const {

	glm::vec3 translation{ Utils::ToVec(Jason::GetArrayFromFieldOptional<float, 3>(data, "translation", std::array{0.0, 0.0, 0.0})) };
	glm::vec3 rotation{ Utils::ToVec(Jason::GetArrayFromFieldOptional<float, 3>(data, "rotation", std::array{0.0, 0.0, 0.0})) };
	glm::vec3 scale{ Utils::ToVec(Jason::GetArrayFromFieldOptional<float, 3>(data, "scale", std::array{1.0, 1.0, 1.0})) };

	return Transform3D{ translation, rotation, scale };
}

Camera SceneOwner::ConstructCamera(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager) const {

	// TODO: Error checking
	Transform3D& transform{ manager.GetComponent<Transform3D>(entityID) };

	float zoom{ Jason::GetFromField<float>(data, "zoom") };
	float thisNear{ Jason::GetFromFieldOptional<float>(data, "near", 0.01f) };
	float thisFar{ Jason::GetFromFieldOptional<float>(data, "far", 100.0f) };
	float aspect{ Jason::GetFromFieldOptional<float>(data, "aspect", 1.0f) };

	return Camera{ &transform, zoom, thisNear, thisFar, aspect };
}

ModelRenderer SceneOwner::ConstructModelRenderer(const nlohmann::json& data, SystemTypes::EntityID entityID, SystemManager& manager) const {

	// TODO: Error checking
	// Transform is a dependency for models
	manager.GetComponent<Transform3D>(entityID);

	std::string source{ Jason::GetFromField<std::string>(data, "source") };

	return ModelRenderer{ source };
}

void SceneOwner::ThrowComponentDependencyNeededError() const {
	// TODO: Add more info
	throw std::runtime_error("Error: Component dependency not met");
}