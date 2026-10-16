#include <Neo/Engine.h>
#include <NeoGame/Game.h>


int main() {
    neo::Engine engine;
    if (!engine.Initialise("NeoGrengine - Editor")) return 1;
    neogame::DemoGame preview(54, 42, 70);
    return engine.Run(preview);
}
