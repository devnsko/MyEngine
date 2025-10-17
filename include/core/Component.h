#pragma once

struct Object;

struct Component {
public:
    Object* object = nullptr;
    bool enabled = true;

    Component() { Init(); };
    virtual ~Component() noexcept = default;

    void setObject(Object* obj) { object = obj; }
    void removeComponent() { object = nullptr; }

    bool isEnabled() const { return enabled; }
    void enable(bool value) { enabled = value; }

    void onAddedComponent(Object& obj) {
        setObject(&obj);
        onAddedImpl(obj);
    }
    virtual void Init() {}

protected:
    virtual void onAddedImpl(Object& obj) {}
};
