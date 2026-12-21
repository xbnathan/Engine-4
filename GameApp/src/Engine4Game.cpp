#include <Engine4game/Game.h> 
#include "../../Log/include/Log.h"

// demo game entry point
int main() 
{
    engine4::Log::Init();
    engine4::Engine engine;
    if (!engine.Initialise("Engine4")) return 1;
    engine4game::DemoGame game(24, 48, 85);

    int a = 2;
    LOG_ENGINE_INFO("Engine initialized successfully. 1 + 1 is: {}", a);
    LOG_WARN("Starting game preview.");
    return engine.Run(game);
}
