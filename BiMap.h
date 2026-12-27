#pragma once
#include <map>
#include <stdexcept>
#include <optional>

template<typename T, typename K>
class BiMap
{
public:
	BiMap(std::initializer_list<std::pair<T, K>> entries);
	
	std::optional<K> getLeftKey(const T t);
	std::optional<T> getRightKey(const K k);
	bool existsInLeft(const T t);
	bool existsInRight(const K k);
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

/// <typeparam name="T">T</typeparam>
/// <typeparam name="K">K</typeparam>
/// <param name="k">The key</param>
/// <returns>the value in the left map whose key in the right map corresponds to k</returns>
template<typename T, typename K>
inline std::optional<T> BiMap<T, K>::getRightKey(const K k)
{
	try {
		return std::optional<T>(this->right_map.at(k));
	}
	catch (std::out_of_range e) {
		return std::nullopt;
	}
}

template<typename T, typename K>
inline bool BiMap<T, K>::existsInLeft(const T t)
{
	return left_map.contains(t);
}

template<typename T, typename K>
inline bool BiMap<T, K>::existsInRight(const K k)
{
	return right_map.contains(k);
}

/// <typeparam name="T">T</typeparam>
/// <typeparam name="K">K</typeparam>
/// <param name="t">The key</param>
/// <returns>the value in the right map whose key in the left map corresponds to t</returns>
template<typename T, typename K>
inline std::optional<K> BiMap<T, K>::getLeftKey(const T t)
{
	try {
		return std::optional<K>(this->left_map.at(t));
	}
	catch (std::out_of_range e) {
		return std::nullopt;
	}
}

