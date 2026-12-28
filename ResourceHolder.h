#pragma once

#include <optional>
#include "ResourceOwner.h"
#include "Jason.h"
#include "NamedSystemManager.h"

template<typename T>
class ResourceHolder : public ResourceOwner {

	// T must derive from Resource
	static_assert(std::is_base_of_v<NotCopyable, T>);

	void CreateInLoaded(std::string_view name);

public:

	ResourceHolder(ResourceType type);

	// tries to load resource from json file
	// returns true if loaded for first time, returns false if already loaded and doesn't need to
	bool TryLoad(std::string_view name) override;

	bool TryUnload(std::string_view name) override;

	// returns true if first load
	bool TryReload(std::string_view name, bool allowFirstLoad = true) override;

	bool TryUnloadAll() override;

	bool IsLoaded(std::string_view name) const override;
	const T& Get(std::string_view name) const;

	T& Get(std::string_view name);

	virtual ~ResourceHolder() = default;

protected:
	virtual T Construct(const nlohmann::json& data) const = 0;

	template<typename... Args>
	void ThrowError(std::string_view msg, Args&&... args);

	template<typename... Args>
	void PrintMessage(std::string_view msg, Args&&... args);

	std::unordered_set<std::string> GetLoadedResourceNames() const override;

	std::unordered_map<std::string, T> LoadedResources;
};

#include "ResourceHolder.tpp"