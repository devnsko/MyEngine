#pragma once
#include "core/Component.h"
#include <vector>

struct Script : Component {
    virtual void Init() {}
    virtual void EarlyInit() {}
    virtual void LateInit() {}
    virtual void Cycle() {}
    virtual void EarlyCycle() {}
    virtual void LateCycle() {}

    void onAddedImpl(Object& obj) override;
};

struct ScriptManager {
    static std::vector<Script*>& Get() {
        static std::vector<Script*> scripts;
        return scripts;
    }

    static void InitAll() {
        for (auto* s : Get()) s->Init();
    }
    static void EarlyInitAll() {
        for (auto* s : Get()) s->EarlyInit();
    }
    static void LateInitAll() {
        for (auto* s : Get()) s->LateInit();
    }
    static void CycleAll() {
        for (auto* s : Get()) s->Cycle();
    }
    static void EarlyCycleAll() {
        for (auto* s : Get()) s->EarlyCycle();
    }
    static void LateCycleAll() {
        for (auto* s : Get()) s->LateCycle();
    }
};
