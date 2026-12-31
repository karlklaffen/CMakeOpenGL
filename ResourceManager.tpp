// #pragma once
//
// template<typename T> requires ResourceUtils::IsResource<T>
// void ResourceManager::SetupType(std::string_view displayName, std::string_view identifier) {
//     TypeTranslator.Set<T>(displayName);
//     GetResourceOwner<T>().SwapCatalogSource(ResourcePath / "catalogs", identifier);
// }
//
// template<typename T> requires ResourceUtils::IsResource<T>
// ResourceOwner& ResourceManager::GetResourceOwner() {
//     if constexpr (std::is_same_v<T, Texture>)
//         return Textures;
//     else if constexpr (std::is_same_v<T, TinyModel>)
//         return Models;
//     else if constexpr (std::is_same_v<T, Cubemap>)
//         return Cubemaps;
//     else if constexpr (std::is_same_v<T, Font>)
//         return Fonts;
//     else if constexpr (std::is_same_v<T, Shader>)
//         return Shaders;
//     else if constexpr (std::is_same_v<T, Interface>)
//         return Interfaces;
//     else if constexpr (std::is_same_v<T, Scene>)
//         return Scenes;
//
//     throw std::runtime_error("Unknown resource type");
// }