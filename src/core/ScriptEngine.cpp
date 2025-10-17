#include "core/Script.h"

void ScriptEngine() {
    
    // Before Input
    ScriptManager::EarlyCycleAll();

    // In-time
    ScriptManager::CycleAll();
}

void LateScriptEngine() {
    // After Render
    ScriptManager::LateCycleAll();
}

void ScriptInit() {
    ScriptManager::EarlyInitAll();
    ScriptManager::InitAll();
    ScriptManager::LateInitAll();
}