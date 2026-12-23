#pragma once

#include <type_traits>

template<typename T>
class Component;

namespace SystemTypes {

    using EntityID = uint16_t;
    using ComponentID = uint16_t;

    template<typename T>
    concept IsComponent = std::is_base_of_v<Component<T>, T>;
}