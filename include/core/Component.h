#pragma once

struct Object;

struct Component {
public:
    Object* object = nullptr;
    bool enabled = true;

    Component() = default;
    virtual ~Component() noexcept = default;

    void setObject(Object* obj) { object = obj; }
    void removeComponent() { object = nullptr; }

    bool isEnabled() const { return enabled; }
    void enable(bool value) { enabled = value; }

    virtual void Init() {}
    virtual void onAddedComponent() {}
};
