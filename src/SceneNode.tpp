#pragma once

#include "SceneNode.hpp"
#include <algorithm>



template <typename T>
SceneNode<T>::SceneNode(std::string name_, const Transform<T> &local)
    : name(std::move(name_)), localTransform(local) {}

template <typename T>
SceneNode<T>::SceneNode(const SceneNode<T> &other)
    : name(other.name), localTransform(other.localTransform) {}

template <typename T>
SceneNode<T> &SceneNode<T>::operator=(const SceneNode<T> &other) {
  if (this == &other)
    return *this;
  removeParent();
  for (SceneNode<T> *child : children) {
    if (child && child->parent == this)
      child->parent = nullptr;
  }
  children.clear();
  name = other.name;
  localTransform = other.localTransform;
  return *this;
}

template <typename T>
SceneNode<T>::~SceneNode() {
  removeParent();
  // Children are non-owned; detach them to avoid dangling parent pointers.
  for (SceneNode<T> *child : children) {
    if (child && child->parent == this)
      child->parent = nullptr;
  }
  children.clear();
}

template <typename T>
bool SceneNode<T>::setParent(SceneNode<T> *parent_) {
  if (parent_ == parent)
    return true;
  if (parent_ == this)
    return false;

  // Reject cycles before changing either side of the relationship.
  for (SceneNode<T> *ancestor = parent_; ancestor; ancestor = ancestor->parent) {
    if (ancestor == this)
      return false;
  }

  if (parent) {
    auto &siblings = parent->children;
    siblings.erase(std::remove(siblings.begin(), siblings.end(), this),
                   siblings.end());
  }
  parent = parent_;
  if (parent &&
      std::find(parent->children.begin(), parent->children.end(), this) ==
          parent->children.end())
    parent->children.push_back(this);
  return true;
}

template <typename T>
bool SceneNode<T>::addChild(SceneNode<T> *child) {
  return child && child->setParent(this);
}

template <typename T>
bool SceneNode<T>::removeChild(SceneNode<T> *child) {
  if (!child || child->parent != this)
    return false;
  return child->setParent(nullptr);
}

template <typename T>
Transform<T> SceneNode<T>::getWorldTransform() const {
  if (!parent)
    return localTransform;
  return Transform<T>::compose(parent->getWorldTransform(), localTransform);
}

template <typename T>
Matrix4<T> SceneNode<T>::getWorldMatrix() const {
  if (!parent)
    return localTransform.toMatrix4();
  return parent->getWorldMatrix() * localTransform.toMatrix4();
}

