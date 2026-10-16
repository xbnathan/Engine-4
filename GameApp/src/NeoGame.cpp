#include <Neo/Engine.h>
#include <NeoGame/Game.h>
#include "../../Log/include/Log.h"

int main() {
    neo::Engine engine;
    if (!engine.Initialise("NeoGrengine")) return 1;
    neogame::DemoGame game(24, 48, 85);
    neo::Log::Init();

    int a = 2;
    LOG_ENGINE_INFO("Engine initialized successfully. 1 + 1 is: {}", a);
    LOG_WARN("Starting game preview.");
    return engine.Run(game);
}
