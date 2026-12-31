#pragma once

#include <unordered_set>
#include <algorithm>
#include <string>
#include <ostream>
#include <map>
#include <unordered_map>
#include <sstream>
#include <set>
#include <format>
#include <type_traits>
#include <bitset>
#include <vector>
#include <iostream>
#include <functional>

#define GLM_ENABLE_EXPERIMENTAL

#include <glm/glm.hpp>
#include <glm/gtx/string_cast.hpp>

namespace Utils { // put some of these into their own files

	enum class ErrorReturn {
		NONE,
		ALREADY_PRESENT,
		ALL_ALREADY_PRESENT,
		SOME_ALREADY_PRESENT,
		NOT_PRESENT,
		NONE_PRESENT,
		SOME_NOT_PRESENT,
	};

	enum class Direction {
		UP,
		DOWN,
		LEFT,
		RIGHT
	};

	struct Rect {
		int X;
		int Y;
		unsigned int Width;
		unsigned int Height;

		std::string ToString() const {
			return std::format("Rect({}, {}, {}, {})", X, Y, Width, Height);
		}
	};

	template<typename T, typename U>
	class OrderedMap {

	public:
		const U& At(const T& key) const {
			return AtIndex(Indices.at(key));
		}

		U& At(const T& key) {
			return AtIndex(Indices.at(key));
		}

		const U& AtIndex(unsigned int index) const {
			return Elements.at(index);
		}

		U& AtIndex(unsigned int index) {
			return Elements.at(index);
		}

	private:
		std::vector<U> Elements;
		std::unordered_map<T, unsigned int> Indices;
	};

	template<typename... T>
	consteval size_t GetNumParameters() {
		return sizeof...(T);
	}

	template<typename T>
	static bool ContainsContainer(T smaller, T larger) {

		for (const auto& val : smaller) {
			if (!larger.contains(val))
				return false;
		}

		return true;
	}

	static bool PointInRect(int px, int py, int x, int y, int w, int h) {
		return (px >= x) && (px <= x + w) && (py >= y) && (py <= y + h);
	}

	static bool PointInRect(glm::vec2 p, Rect rect) {
		return (p.x >= rect.X) && (p.x <= rect.X + rect.Width) && (p.y >= rect.Y) && (p.y <= rect.Y + rect.Height);
	}

	static size_t FindFirstCharLoopingBackwards(std::string_view str, char c, unsigned int start) {
		// loop backwards to find first previous char
		size_t i = start;
		while (i > 0 && str.at(i) != c) {
			i--;
		}

		return i;
	}

	static size_t FindFirstCharLoopingBackwards(std::string_view str, char c, std::string_view::const_iterator it) {
		return FindFirstCharLoopingBackwards(str, c, it - str.begin());
	}

	static std::vector<std::string> SeparateTextLines(const std::string& text) {
		std::stringstream textstream(text);
		std::string piece;

		std::vector<std::string> texts;

		while (std::getline(textstream, piece, '\n'))
			texts.push_back(piece);

		return texts;
	}

	template<typename T>
	static void Insert(std::unordered_set<T>& original, const std::unordered_set<T>& added) {
		original.insert(added.begin(), added.end());
	}

	template<typename T>
	static std::unordered_set<T> InFirstNotSecond(const std::unordered_set<T>& first, const std::unordered_set<T>& second) {

		std::unordered_set<T> result;

		for (const T& element : first)
			if (!second.contains(element))
				result.insert(element);

		return result;
	}

	template<typename T>
	static std::string VecToString(const std::vector<T>& v) {
		std::stringstream ss;

		ss << "{";

		for (size_t i{0}; i < v.size(); ++i) {
			ss << v.at(i);
			if (i < v.size() - 1)
				ss << ", ";
		}

		ss << "}";

		return ss.str();
	}

	template<typename T, size_t S>
	static glm::vec<S, T> ToVec(const std::array<T, S>& arr) {
		glm::vec<S, T> vec{ 0 };

		for (size_t i = 0; i < arr.size(); i++) {
			vec[i] = arr.at(i);
		}

		return vec;
	}

	template<typename T>
	struct IsStdArray : std::false_type {};

	template<typename U, int N>
	struct IsStdArray<std::array<U, N>> : std::true_type {};

	template<typename T>
	struct IsVector : std::false_type {};

	template<typename U>
	struct IsVector<std::vector<U>> : std::true_type {};

	template<typename T>
	struct IsBitset : std::false_type {};

	template<int N>
	struct IsBitset<std::bitset<N>> : std::true_type {};

	// credit to https://www.reddit.com/r/cpp_questions/comments/8yqr9a/sfinae_is_std_array/

	static std::vector<size_t> StringMultipleFind(std::string_view whole, std::string_view part) {
		size_t start{ 0 };

		std::vector<size_t> idxs{};

		while (start < whole.size()) {
			size_t foundIdx{ whole.find(part, start) };

			if (foundIdx == std::string_view::npos)
				return idxs;

			idxs.push_back(foundIdx);
			start = foundIdx + 1;
		}

		return idxs;
	}

	template<typename... Args>
	static std::string Format(std::string_view templateStr, Args&&... args);

	template<typename... Args>
	static void ThrowFormattedError(std::string_view templateStr, Args&&... args) {
		throw std::runtime_error(Format(templateStr, std::forward<Args>(args)...));
	}

	static std::string ReplaceTargetWithStrings(std::string_view templateStr, std::string_view target, const std::vector<std::string>& replaceStrs) {
		std::vector<size_t> replaceIdxs{ StringMultipleFind(templateStr, target) };

		if (replaceStrs.size() != replaceIdxs.size())
			ThrowFormattedError("Error: too many or too few replaceStrs for format targets");

		if (replaceIdxs.empty())
			return std::string{ templateStr };

		std::string cur{};

		//"this {} is a {}, hello";

		size_t startIdx{ 0 };

		for (size_t i{ 0 }; i < replaceIdxs.size(); ++i) {

			size_t curIdx{ replaceIdxs.at(i) };
			cur += templateStr.substr(startIdx, curIdx - startIdx); // add part before replace target
			cur += replaceStrs.at(i); // add replace target
			std::cout << replaceStrs.at(i) << std::endl;
			
			startIdx = curIdx + target.size();
		}

		cur += templateStr.substr(startIdx);

		return cur;
	}

	// only {} not {0} works aga
	template<typename... Args>
	static std::string Format(std::string_view templateStr, Args&&... args) {
		std::vector<std::string> words{};

		auto addToWords{

			[&words]

			<typename T>
			(T&& t) {
				words.push_back(std::format("{}", t));
			}
		};

		(addToWords(args), ...);

		return ReplaceTargetWithStrings(templateStr, "{}", words);
	}

	template<typename T>
	static bool AreSameObject(const T& o1, const T& o2) {
		return &o1 == &o2;
	}

	template<template<typename...> typename B, typename D>
	concept IsBaseOfTemplate = requires (D d) {
		[]<typename... Ts>(B<Ts...> b){}(d);
	};

	// credit: https://stackoverflow.com/questions/73034238/check-if-class-is-derived-from-templated-class

	template<typename T = std::runtime_error> requires requires (T& t) {
		t.what();
	}
	void ExpectError(const std::function<void()>& func,
					 const std::string& noErrorMsg = "No error thrown",
					 const std::optional<std::string>& expectedErrorMsg = {},
					 const std::string& wrongErrorMsg = "Unexpected error thrown") {
		try {
			func();
		}
		catch (T& t) {
			if (!expectedErrorMsg)
				return;
			if (t.what() == expectedErrorMsg)
				return;
			throw std::runtime_error(wrongErrorMsg);
		}

		throw std::runtime_error(noErrorMsg);
	}

	template<typename T>
	class TypeMapper {

	public:
		using IDType = uint16_t;

		TypeMapper() : NextID{0} {

		}

		template<typename U>
		void Set(const std::string& str) {
			Mapping[GetID<U>()] = str;
		}

		template<typename U>
		std::string_view Get() {
			IDType id{GetID<T>()};
			const auto it{Mapping.find(id)};

			if (it == Mapping.end())
				ThrowFormattedError("Type with id {} not found", id);

			return it->second;
		}

	private:

		template<typename U>
		IDType GetID() {
			static IDType id{NextID++};
			return id;
		}

		IDType NextID;
		std::unordered_map<IDType, T> Mapping;
	};

};

// template<typename T, size_t N, size_t S>
// std::ostream& operator<<(std::ostream& stream, const glm::mat<N, S, T> mat) {
// 	stream << glm::to_string(mat);
// 	return stream;
// }