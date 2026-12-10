#pragma once

#include "Transform.hpp"
#include <string>
#include <vector>

// Generic, non-owning scene-graph node. The scene/asset owns node lifetimes.
#include <type_traits>

template <typename T>
class [[deprecated("SceneNode is temporary and may be removed in a future version")]]
SceneNode {
  static_assert(std::is_arithmetic_v<T>,
                "SceneNode<T> requires an arithmetic type");

private:
  std::string name;
  SceneNode<T> *parent = nullptr;
  std::vector<SceneNode<T> *> children;
  Transform<T> localTransform = Transform<T>::identity();

public:
  explicit SceneNode(std::string name_ = {},
                     const Transform<T> &local = Transform<T>::identity());
  virtual ~SceneNode();

  // Copying duplicates node data, not graph links. The copy starts detached.
  SceneNode(const SceneNode<T> &other);
  SceneNode<T> &operator=(const SceneNode<T> &other);

  const std::string &getName() const { return name; }
  void setName(const std::string &name_) { name = name_; }

  SceneNode<T> *getParent() const { return parent; }
  const std::vector<SceneNode<T> *> &getChildren() const { return children; }
  bool setParent(SceneNode<T> *parent_);
  bool addChild(SceneNode<T> *child);
  bool removeChild(SceneNode<T> *child);
  void removeParent() { setParent(nullptr); }

  const Transform<T> &getLocalTransform() const { return localTransform; }
  void setLocalTransform(const Transform<T> &transform) { localTransform = transform; }
  Transform<T> getWorldTransform() const;
  Matrix4<T> getWorldMatrix() const;

};

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#endif
using SceneNodeF [[deprecated("SceneNode is temporary and may be removed in a future version")]] =
    SceneNode<float>;
using SceneNodeD [[deprecated("SceneNode is temporary and may be removed in a future version")]] =
    SceneNode<double>;
#if defined(__clang__)
#pragma clang diagnostic pop
#endif

#include "SceneNode.tpp"
