#pragma once

#include "Utils.h"

template<typename... Args>
void Application::ThrowError(const std::string& templateMsg, Args&&... args) {
    Utils::ThrowFormattedError("Application Error: " + templateMsg, std::forward<Args>(args)...);
}