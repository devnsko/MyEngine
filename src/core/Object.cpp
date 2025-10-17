#include "core/Object.h"
#include "core/Component.h"

Object::Object() : transform(Vec3::zero, Vec3::one, Vec3::zero) {
    components.push_back(&transform);
    transform.onAddedComponent(*this);
    initComponents();
}

void Object::initComponents() {}

void Object::addComponent(std::unique_ptr<Component> c) {
    c->onAddedComponent(*this);
    components.push_back(std::move(c));
}

void Object::AddChild(std::unique_ptr<Object> child) {
    child->parent = this;
    children.push_back(std::move(child));
}

void Object::AddChildren(std::initializer_list<std::unique_ptr<Object>> childrenList) {
    for (auto& obj : childrenList)
        AddChild(std::move(const_cast<std::unique_ptr<Object>&>(obj)));
}

void Object::SetParent(Object* newParent) {
    if (newParent) {
        newParent->AddChild(std::unique_ptr<Object>(this));
    }
}

void Object::printTree(int level) const {
    std::string comps;
    for (auto& c : components) {
        comps += typeid(*c).name();
        comps += ", ";
    }

    std::cout << std::string(level, '|') << " "
              << typeid(*this).name() << " components: "
              << comps << "\n";

    for (auto& child : children)
        child->printTree(level + 1);
}