#pragma once

#include <type_traits>

#include "Utils.h"

template<typename T, typename... Reqs>
class Component;

class SystemValues;

namespace SystemTypes {

    using EntityID = uint16_t;
    using ComponentID = uint16_t;

    template<typename T>
    concept IsComponent = Utils::IsBaseOfTemplate<Component, T>;

    SystemValues& GetValues();

}