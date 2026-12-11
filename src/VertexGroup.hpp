#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <type_traits>

template <typename T> class VertexGroup {
  static_assert(std::is_arithmetic_v<T>,
                "VertexGroup<T> requires an arithmetic type");

public:
  std::string name;
  std::map<uint32_t, T> weights;

  VertexGroup() = default;
  explicit VertexGroup(const std::string &name_);

  size_t size() const;
  bool empty() const;
  bool contains(uint32_t vertexIndex) const;
  T weight(uint32_t vertexIndex) const;

  void setWeight(uint32_t vertexIndex, T weight);
  bool remove(uint32_t vertexIndex);
  void clear();

  T *find(uint32_t vertexIndex);
  const T *find(uint32_t vertexIndex) const;

  bool operator==(const VertexGroup<T> &other) const;
  bool operator!=(const VertexGroup<T> &other) const;
};

using VertexGroupF = VertexGroup<float>;
using VertexGroupD = VertexGroup<double>;

#include "VertexGroup.tpp"
