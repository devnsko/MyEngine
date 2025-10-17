#include "core/Component.h"
#include "core/Renderer.h"

void Renderer::onAddedImpl(Object& obj) {
    RendererManager::Get().push_back(this);
}