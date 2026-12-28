#pragma once

template<typename... Args>
void ResourceOwner::ThrowError(const std::string& templateMessage, Args&&... args) const {
    Utils::ThrowFormattedError("ResourceOwner Error: " + templateMessage, std::forward<Args>(args)...);
}