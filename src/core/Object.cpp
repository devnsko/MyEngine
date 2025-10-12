#include "core/Object.h"
#include "core/Component.h"

Object::~Object() {
    for (auto* c : components)
        if (c != &transform) delete c;
    for (auto* child : children)
        delete child;
}

Object::Object() : transform({0, 0}, {1, 1}, {0, 0}) {
    components.push_back(&transform);
    initComponents();
}

void Object::initComponents() {}

void Object::addComponent(Component* component) {
    components.push_back(component);
    component->setObject(this);
    component->onAddedComponent();
}

void Object::AddChild(Object* child) {
    children.push_back(child);
    child->parent = this;
}

void Object::AddChildren(std::initializer_list<Object*> childrenList) {
    for (Object* obj : childrenList)
        AddChild(obj);
}

void Object::SetParent(Object* newParent) {
    newParent->AddChild(this);
}

void Object::printTree(int level) const {
    std::string comps;
    for (auto* c : components) {
        comps += typeid(*c).name();
        comps += ", ";
    }
    std::cout << std::string(level, '|') << " "
              << typeid(*this).name() << " components: "
              << comps << "\n";
    for (auto* child : children)
        child->printTree(level + 1);
}
