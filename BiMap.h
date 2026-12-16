#pragma once
#include <map>
#include <stdexcept>
#include <optional>

template<typename T, typename K>
class BiMap
{
public:
	BiMap(std::initializer_list<std::pair<T, K>> entries);
	
	std::optional<K> getFromLeft(T t);
	std::optional<T> getFromRight(K k);
private:
	std::map<T, K> left_map;
	std::map<K, T> right_map;
};

template<typename T, typename K>
inline BiMap<T, K>::BiMap(std::initializer_list<std::pair<T, K>> entries)
{
	for (const auto& [key, value] : entries) {
		this->left_map[key] = value;
		this->right_map[value] = key;
	}
}

template<typename T, typename K>
inline std::optional<K> BiMap<T, K>::getFromLeft(T t)
{
	try {
		return std::optional<T>(this->left_map.at(t));
	}
	catch (std::out_of_range e) {
		return std::nullopt;
	}
}

template<typename T, typename K>
inline std::optional<T> BiMap<T, K>::getFromRight(K k)
{
	try {
		return std::optional<T>(this->left_map.at(k));
	}
	catch (std::out_of_range e) {
		return std::nullopt;
	}
}

