#include "core/Script.h"
#include <iostream>

void Script::onAddedComponent() {
    // std::cout << "Script Added" << std::endl;
    ScriptManager::Get().push_back(this);
}