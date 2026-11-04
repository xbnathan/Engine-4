#include "NeoGame/Game.h"

#include <Neo/Engine.h>
#include <Neo/Renderer.h>
#include <Neo/Texture.h>
#include "Neo/GameObject.h"
#include "Neo/Transform.h"

#include <Neo/ResourceManager.h>
#include <Neo/VFS.h>
#include <Neo/DFS.h>
#include <Neo/ZFS.h>

#include "../Components/PlayerController.h"
#include "../Components/TestComponent.h"
#include "../Components/TransformTest.h"
#include "../Components/CollisionComponent.h"

#include "Tests/GameObjectTest.h"   

#include <algorithm>
#include <cmath>
#include <vector>

namespace neogame {

    DemoGame::DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
    {
    }

    bool DemoGame::Start(neo::Engine& engine)
    {
        auto& files = engine.FileSystem();
        const auto archive = engine.BasePath() / "Resources.zip";

        // Mount names are virtual. The two arguments below identify a zip on disk and a root folder inside the zip.
        files.Mount("zipAssets", std::make_unique<neo::ZFS>(archive, "Resources"));
        // The same interface can point at ordinary files instead of an archive.
        files.Mount("dirAssets", std::make_unique<neo::DFS>(engine.BasePath() / "Resources"));
        // Choose a deeper zip root to give those files a shorter virtual path.
        files.Mount("text", std::make_unique<neo::ZFS>(archive, "Resources/Text"));

        // The manager caches a shared string and prints its contents
        //spdlog::info("{}", engine.Resources().LoadText("text/Welcome.txt"));

        //You could also load "dirAssets/Sonic.png"
        texture = engine.Resources().LoadTexture("zipAssets/Textures/Omori_Sprite.png");
		floortexture = engine.Resources().LoadTexture("zipAssets/Textures/floorTex.jpg");

        previousTime_ = currentTime_ = 0.0f;

        player_.AddComponent<neo::Transform>();

        auto* playerTransform = player_.GetComponent<neo::Transform>();

        playerTransform->SetScale({ 48.0f, 48.0f });

        playerController_ = player_.AddComponent<neogame::PlayerController>();

        auto* playerCollider = player_.AddComponent<neogame::CollisionComponent>();

        playerCollider->size = { 48.0f, 48.0f };
        
        player_.Start();


        floor_.AddComponent<neo::Transform>();

        auto* floorTransform = floor_.GetComponent<neo::Transform>();

        floorTransform->SetPosition({ 0.0f, 300.0f });
		floorTransform->SetScale({ 640.0f, 128.0f });

        auto* floorCollider = floor_.AddComponent<neogame::CollisionComponent>();

        floorCollider->size = { 640.0f, 128.0f };

        floor_.Start();

        if (!neogame::TestGameObject())
            LOG_WARN("Some GameObject tests failed.");

        return true;
    }

    void DemoGame::FixedUpdate(neo::Engine&, float seconds)
    {
        previousTime_ = currentTime_;
        currentTime_ += seconds;

        bool up = input_.IsKeyDown(neo::Key::Up);
        bool down = input_.IsKeyDown(neo::Key::Down);
        bool left = input_.IsKeyDown(neo::Key::Left);
        bool right = input_.IsKeyDown(neo::Key::Right);

        playerController_->SetMovementInput(up, down, left, right);

        // Update GameObjects
        player_.Update(seconds);
        floor_.Update(seconds);

        // Gather objects to check
        std::vector<neo::GameObject*> objects = {&player_, &floor_};

        // Check collisions
        collisionSystem_.Update(objects);

        input_.Update();
    }

    void DemoGame::Render(neo::Engine& engine)
    {
        engine.Graphics().Clear(173, 216, 230);

        if (texture)
        {
            auto* transform = player_.GetComponent<neo::Transform>();

            if (transform)
            {
                neo::Vector2 position = transform->GetPosition();
				neo::Vector2 scale = transform->GetScale();

                engine.Graphics().DrawSpriteImmediate(
                    *texture,
                    {
                        position.x,
                        position.y,
                        scale.x,
                        scale.y
                    }
                );
            }
        }

        if (floortexture)
        {
            auto* transform = floor_.GetComponent<neo::Transform>();

            if (transform)
            {
                neo::Vector2 position = transform->GetPosition();
                neo::Vector2 scale = transform->GetScale();

                engine.Graphics().DrawSpriteImmediate(
                    *floortexture,
                    {
                        position.x,
                        position.y,
                        scale.x,
                        scale.y
                    }
                );
            }
        }
    }


    void DemoGame::Stop(neo::Engine& engine) {
        engine.FileSystem().Unmount("text");
        engine.FileSystem().Unmount("dirAssets");
        engine.FileSystem().Unmount("zipAssets");
    }

}
