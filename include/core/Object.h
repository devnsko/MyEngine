#pragma once
#include "core/Transform.h"
#include <vector>
#include <initializer_list>
#include <typeinfo>
#include <iostream>
#include <memory>

struct Component;

struct Object {
    
    Transform transform;
    std::vector<std::unique_ptr<Component>> components;
    std::vector<std::unique_ptr<Object>> children;
    Object* parent = nullptr;
    
    Object();
    virtual ~Object() = default;

    void initComponents();
    void addComponent(std::unique_ptr<Component> component);
    void AddChild(std::unique_ptr<Object> child);
    void AddChildren(std::initializer_list<std::unique_ptr<Object>> childrenList);
    void SetParent(Object* newParent);

    template <typename T>
    T* getComponent();

    template <typename T>
    std::vector<T*> getComponents();

    void printTree(int level = 0) const;
};

template <typename T>
T* Object::getComponent() {
    for (Component* c : components)
        if (auto* casted = dynamic_cast<T*>(c))
            return casted;
    return nullptr;
}

template <typename T>
std::vector<T*> Object::getComponents() {
    std::vector<T*> result;
    for (Component* c : components)
        if (auto* casted = dynamic_cast<T*>(c))
            result.push_back(casted);
    return result;
}
