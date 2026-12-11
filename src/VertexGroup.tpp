#pragma once

#include "VertexGroup.hpp"

template <typename T>
VertexGroup<T>::VertexGroup(const std::string &name_) : name(name_) {}

template <typename T> size_t VertexGroup<T>::size() const {
  return weights.size();
}

template <typename T> bool VertexGroup<T>::empty() const {
  return weights.empty();
}

template <typename T>
bool VertexGroup<T>::contains(uint32_t vertexIndex) const {
  return weights.find(vertexIndex) != weights.end();
}

template <typename T> T VertexGroup<T>::weight(uint32_t vertexIndex) const {
  const auto it = weights.find(vertexIndex);
  return it != weights.end() ? it->second : T{};
}

template <typename T>
void VertexGroup<T>::setWeight(uint32_t vertexIndex, T value) {
  weights[vertexIndex] = value;
}

template <typename T> bool VertexGroup<T>::remove(uint32_t vertexIndex) {
  return weights.erase(vertexIndex) != 0;
}

template <typename T> void VertexGroup<T>::clear() { weights.clear(); }

template <typename T> T *VertexGroup<T>::find(uint32_t vertexIndex) {
  const auto it = weights.find(vertexIndex);
  return it != weights.end() ? &it->second : nullptr;
}

template <typename T>
const T *VertexGroup<T>::find(uint32_t vertexIndex) const {
  const auto it = weights.find(vertexIndex);
  return it != weights.end() ? &it->second : nullptr;
}

template <typename T>
bool VertexGroup<T>::operator==(const VertexGroup<T> &other) const {
  return name == other.name && weights == other.weights;
}

template <typename T>
bool VertexGroup<T>::operator!=(const VertexGroup<T> &other) const {
  return !(*this == other);
}
