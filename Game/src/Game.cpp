#include "NeoGame/Game.h"

#include <Neo/Engine.h>
#include <Neo/Renderer.h>
#include <Neo/Texture.h>
#include "Neo/GameObject.h"
#include "Neo/Transform.h"

#include "../Components/PlayerController.h"
#include "../Components/TestComponent.h"
#include "../Components/TransformTest.h"

#include "Tests/GameObjectTest.h"   

#include <algorithm>
#include <cmath>

namespace neogame {

    DemoGame::DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
        : red_(red), green_(green), blue_(blue) {
    }

    bool DemoGame::Start(neo::Engine& engine)
    {
        previousTime_ = currentTime_ = 0.0f;

        texture = engine.GetRenderer().LoadTexture("Resources/Textures/test.png");

        player_.AddComponent<neo::Transform>();
        playerController_ = player_.AddComponent<neogame::PlayerController>();

        player_.Start();

        if (!neogame::TestGameObject())
            LOG_WARN("Some GameObject tests failed.");

        return true;
    }

    void DemoGame::FixedUpdate(neo::Engine&, float seconds) {
        previousTime_ = currentTime_;
        currentTime_ += seconds;

        player_.FixedUpdate(seconds);
    }

    void DemoGame::Render(neo::Engine& engine) {
        const float time = previousTime_ + (currentTime_ - previousTime_);
        const int glow = static_cast<int>(16.0f * (1.0f + std::sin(time)));

        engine.Clear(red_, green_, static_cast<std::uint8_t>(std::min(255, int(blue_) + glow)));

        if (texture) {
            engine.GetRenderer().DrawSpriteImmediate(
                *texture,
                { 100.0f, 100.0f, 128.0f, 128.0f }
            );
        }
    }

    void DemoGame::Stop(neo::Engine&) {}

}
