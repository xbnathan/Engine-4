#include <engine4/Engine.h>
#include <engine4game/Game.h>
#include <Log.h>


int main() {
    engine4::Log::Init();
    engine4::Engine engine;
    if (!engine.Initialise("engine4Grengine - Editor")) return 1;
    engine4game::DemoGame preview(54, 42, 70);
    return engine.Run(preview);
}
