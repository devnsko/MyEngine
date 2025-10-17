#include "core/Script.h"
#include <iostream>

void Script::onAddedImpl(Object& obj) {
    ScriptManager::Get().push_back(this);
}