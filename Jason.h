#pragma once

#include <vector>
#include <bitset>
#include <unordered_map>
#include <format>

#include "json.hpp"
#include "Utils.h"

class Jason {

public:

	template<typename T>
	static bool IsCorrectType(const nlohmann::json& json) {
		return GetJsonType<T>() == json.type();
	}

	template<typename T>
	static T GetFromField(const nlohmann::json& base, std::string_view fieldName) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			ThrowError("{} is not present with no default", std::format("'{}'", fieldName));

		const nlohmann::json& val{ it.value() };

		ValidateType<T>(val, fieldName);

		return val;
	}

	/*template<typename T, typename... Args>
	static T GetFromFieldOptional(const nlohmann::json& base, std::string_view fieldName, Args&&... args) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return T{ std::forward<Args>(args)... };

		return GetFromField<T>(base, fieldName);
	}*/

	template<typename T>
	static T GetFromFieldOptional(const nlohmann::json& base, std::string_view fieldName, const T& t) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return t;

		return GetFromField<T>(base, fieldName);
	}

	template<typename T, typename V>
	static V GetFromFieldAndMap(const nlohmann::json& base, std::string_view fieldName, const std::unordered_map<T, V>& mapping) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			ThrowError("{} is not present with no default", fieldName);

		T val = GetFromField<T>(base, fieldName);

		auto mapIt{ mapping.find(val) };

		if (mapIt == mapping.cend())
			ThrowError("{} value not present in mapping", fieldName);

		return mapIt->second;
	}

	/*template<typename T, typename V, typename... Args>
	static V GetFromFieldAndMapOptional(const nlohmann::json& base, std::string_view fieldName, const std::unordered_map<T, V>& mapping, Args&&... args) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return V{ std::forward<Args>(args)... };

		T val{ GetFromField<T>(base, fieldName) };

		auto mapIt{ mapping.find(val) };

		if (mapIt == mapping.cend())
			ThrowError("{} value not present in mapping", fieldName);

		return mapIt->second;
	}*/

	template<typename T, typename V>
	static V GetFromFieldAndMapOptional(const nlohmann::json& base, std::string_view fieldName, const std::unordered_map<T, V>& mapping, const V& v) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return v;

		T val = GetFromField<T>(base, fieldName);

		auto mapIt{ mapping.find(val) };

		if (mapIt == mapping.cend())
			ThrowError("{} value not present in mapping", fieldName);

		return mapIt->second;
	}

	template<typename T>
	static std::vector<T> GetVectorFromField(const nlohmann::json& base, std::string_view fieldName) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			ThrowError("{} is not present with no default", fieldName);

		std::vector<T> vec{};

		const nlohmann::json& val = it.value();

		ValidateType(val, nlohmann::detail::value_t::array, fieldName);

		size_t i{ 0 };
		for (const nlohmann::json& element : val) {
			ValidateType<T>(element, std::format("{}[{}]", fieldName, i));
			vec.push_back(element);
			++i;
		}

		return vec;
	}

	/*template<typename T, typename... Args>
	static std::vector<T> GetVectorFromFieldOptional(const nlohmann::json& base, std::string_view fieldName, Args&&... args) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return std::vector<T>{std::forward<Args>(args)...};

		return GetVectorFromField<T>(base, fieldName);
	}*/

	template<typename T>
	static std::vector<T> GetVectorFromFieldOptional(const nlohmann::json& base, std::string_view fieldName, const std::vector<T>& v = {}) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return v;

		return GetVectorFromField<T>(base, fieldName);
	}

	template<typename T, typename V>
	static std::vector<V> GetVectorFromFieldAndMap(const nlohmann::json& base, std::string_view fieldName, const std::unordered_map<T, V>& mapping) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			ThrowError("{} is not present with no default", fieldName);

		std::vector<V> vec{};

		const nlohmann::json& val = it.value();

		ValidateType(val, nlohmann::detail::value_t::array, fieldName);

		size_t i{ 0 };
		for (const nlohmann::json& element : val) {
			std::string elementName{ std::format("{}[{}]", fieldName, i) };

			ValidateType<T>(element, elementName);

			auto mapIt{ mapping.find(element) };

			if (mapIt == mapping.cend())
				ThrowNotInMappingError(elementName);

			vec.push_back(mapIt->second);
			++i;
		}

		return vec;
	}

	/*template<typename T, typename V, typename... Args>
	static std::vector<V> GetVectorFromFieldAndMapOptional(const nlohmann::json& base, std::string_view fieldName, const std::unordered_map<T, V>& mapping, Args... args) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return V{ args };

		return GetVectorFromFieldAndMap<T, V>(base, fieldName, mapping);
	}*/

	template<typename T, typename V>
	static std::vector<V> GetVectorFromFieldAndMapOptional(const nlohmann::json& base, std::string_view fieldName, const std::unordered_map<T, V>& mapping, const std::vector<V>& v) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return v;

		return GetVectorFromFieldAndMap<T, V>(base, fieldName, mapping);
	}

	template<typename T, int N>
	static std::array<T, N> GetArrayFromField(const nlohmann::json& base, std::string_view fieldName) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			ThrowNotPresentError(fieldName);

		std::array<T, N> arr{};

		const nlohmann::json& val = it.value();

		ValidateType(val, nlohmann::detail::value_t::array, fieldName);

		size_t i{ 0 };
		for (const nlohmann::json& element : val) {
			ValidateType<T>(element, std::format("{}[{}]", fieldName, i));
			arr[i++] = element;
		}

		return arr;
	}

	/*template<typename T, int N, typename... Args>
	static std::array<T, N> GetArrayFromFieldOptional(const nlohmann::json& base, std::string_view fieldName, Args&&... args) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return std::array<T, N>{std::forward<Args>(args)...};

		return GetArrayFromField<T, N>(base, fieldName);
	}*/

	template<typename T, int N>
	static std::array<T, N> GetArrayFromFieldOptional(const nlohmann::json& base, std::string_view fieldName, const std::array<T, N>& arr) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return arr;

		return GetArrayFromField<T, N>(base, fieldName);
	}

	template<typename T, typename V, int N>
	static std::array<V, N> GetArrayFromFieldAndMap(const nlohmann::json& base, std::string_view fieldName, const std::unordered_map<T, V>& mapping) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			ThrowNotPresentError(fieldName);

		std::array<T, N> arr{};

		const nlohmann::json& val = it.value();

		ValidateType(val, nlohmann::detail::value_t::array, fieldName);

		size_t i{ 0 };
		for (const nlohmann::json& element : val) {
			std::string elementName{ std::format("{}[{}]", fieldName, i) };

			ValidateType<T>(element, elementName);

			auto mapIt{ mapping.find(element) };

			if (mapIt == mapping.cend())
				ThrowNotInMappingError(elementName);

			arr[i++] = mapIt->second;
		}

		return arr;
	}

	template<typename T, typename V, int N>
	static std::array<V, N> GetArrayFromFieldAndMapOptional(const nlohmann::json& base, std::string_view fieldName, const std::unordered_map<T, V>& mapping, const std::array<V, N>& arr) {
		nlohmann::json::const_iterator it{ base.find(fieldName) };

		if (it == base.end())
			return arr;

		return GetArrayFromFieldAndMap(base, fieldName, mapping);
	}

	template<typename T>
	static nlohmann::detail::value_t GetJsonType() {

		if constexpr (Utils::IsStdArray<T>::value) {
			return nlohmann::detail::value_t::array;
		}
		
		else if constexpr (Utils::IsBitset<T>::value) {
			return nlohmann::detail::value_t::binary;
		}

		else if constexpr (std::is_same_v<bool, T>) {
			return nlohmann::detail::value_t::boolean;
		}

		// discarded, null not used

		else if constexpr (std::is_same_v<float, T>) {
			return nlohmann::detail::value_t::number_float;
		}

		else if constexpr (std::is_same_v<int, T>) {
			return nlohmann::detail::value_t::number_integer;
		}

		else if constexpr (std::is_same_v<uint32_t, T>) {
			return nlohmann::detail::value_t::number_unsigned;
		}

		else if constexpr (std::is_base_of_v<nlohmann::json, T>) {
			return nlohmann::detail::value_t::object;
		}

		else if constexpr (std::is_base_of_v<std::string, T>) {
			return nlohmann::detail::value_t::string;
		}
		else {
			throw std::runtime_error("JSON type not specified");
		}
	}

	static std::string TypeToString(nlohmann::detail::value_t type) {
		switch (type) {
		case nlohmann::detail::value_t::array:
			return "array";
		case nlohmann::detail::value_t::binary:
			return "binary";
		case nlohmann::detail::value_t::boolean:
			return "boolean";
		case nlohmann::detail::value_t::discarded:
			return "discarded";
		case nlohmann::detail::value_t::null:
			return "null";
		case nlohmann::detail::value_t::number_float:
			return "float";
		case nlohmann::detail::value_t::number_integer:
			return "integer";
		case nlohmann::detail::value_t::number_unsigned:
			return "unsigned int";
		case nlohmann::detail::value_t::object:
			return "object";
		case nlohmann::detail::value_t::string:
			return "string";
		}

		throw std::runtime_error("nlohmann::detail::value_t did not meet any values aka: FUBAR");
	}

	private:

		template<typename... Args>
		static void ThrowError(const std::string& templateStr, Args&&... args) {
			throw std::runtime_error("JSON Parse Error: " + Utils::Format(templateStr, std::forward<Args>(args)...));
		}

		static void ThrowNotPresentError(std::string_view fieldName) {
			ThrowError("{} is not present with no default", fieldName);
		}

		static void ThrowNotInMappingError(std::string_view fieldName) {
			ThrowError("{} key not present in mapping", fieldName);
		}

		static void ThrowNotExpectedTypeError(std::string_view fieldName, nlohmann::detail::value_t actualType, nlohmann::detail::value_t expectedType) {
			ThrowError("{} is not expected type ({} instead of {})", fieldName, TypeToString(actualType), TypeToString(expectedType));
		}

		template<typename T>
		static void ValidateType(const nlohmann::json& json, std::string_view fieldName) {
			nlohmann::detail::value_t expectedType = nlohmann::detail::value_t::null;

			try {
				expectedType = GetJsonType<T>();
			}
			catch (std::runtime_error& e) {
				ThrowError("When finding fieldName {} - {}", fieldName, e.what());
			}

			ValidateType(json, expectedType, fieldName);
		}

		static void ValidateType(const nlohmann::json& json, nlohmann::detail::value_t expectedType, std::string_view fieldName) {
			nlohmann::detail::value_t actualType{ json.type() };

			if (expectedType != actualType) {
				if ((expectedType == nlohmann::detail::value_t::number_float &&
					(actualType == nlohmann::detail::value_t::number_unsigned || actualType == nlohmann::detail::value_t::number_integer))
					||
					(expectedType == nlohmann::detail::value_t::number_integer && actualType == nlohmann::detail::value_t::number_unsigned))
					return;
				ThrowNotExpectedTypeError(fieldName, actualType, expectedType);
			}
		}
};