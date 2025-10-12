#pragma once
#include "core/Transform.h"
#include <vector>
#include <initializer_list>
#include <typeinfo>
#include <iostream>

struct Component;

struct Object {
    virtual ~Object();

    Transform transform;
    std::vector<Component*> components;
    std::vector<Object*> children;
    Object* parent = nullptr;

    Object();

    void initComponents();
    void addComponent(Component* component);
    void AddChild(Object* child);
    void AddChildren(std::initializer_list<Object*> childrenList);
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
