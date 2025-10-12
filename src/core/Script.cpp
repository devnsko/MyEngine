#include "core/Script.h"

void Script::onAddedComponent() {
    ScriptManager::Get().push_back(this);
}