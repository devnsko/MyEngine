#include "core/Component.h"
#include "core/Renderer.h"

void Renderer::onAddedComponent() {
    RendererManager::Get().push_back(this);
}