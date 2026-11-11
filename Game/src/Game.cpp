#include "engine4game/Game.h"

#include <engine4/Engine.h>
#include <engine4/Renderer.h>
#include <engine4/Texture.h>
#include "engine4/GameObject.h"
#include "engine4/Transform.h"
#include "engine4/PhysicsComponent.h"

#include "../Engine4/SceneSerialiser.h"

#include <engine4/ResourceManager.h>
#include <engine4/VFS.h>
#include <engine4/DFS.h>
#include <engine4/ZFS.h>

#include "../Components/PlayerController.h"
#include "../Components/TestComponent.h"
#include "../Components/TransformTest.h"
#include "../Components/CollisionComponent.h"

#include "Tests/GameObjectTest.h"   

#include <algorithm>
#include <cmath>
#include <vector>
#include <box2d/box2d.h>

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include <imgui_impl_sdlrenderer3.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_properties.h>
#include <iostream>
#include <Engine4/SceneSerializer.h>

namespace engine4game {

    DemoGame::DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
    {
    }

    bool DemoGame::Start(engine4::Engine& engine)
    {
        auto& files = engine.FileSystem();
        const auto archive = engine.BasePath() / "Resources.zip";

        // Mount names are virtual. The two arguments below identify a zip on disk and a root folder inside the zip.
        files.Mount("zipAssets", std::make_unique<engine4::ZFS>(archive, "Resources"));
        // The same interface can point at ordinary files instead of an archive.
        files.Mount("dirAssets", std::make_unique<engine4::DFS>(engine.BasePath() / "Resources"));
        // Choose a deeper zip root to give those files a shorter virtual path.
        files.Mount("text", std::make_unique<engine4::ZFS>(archive, "Resources/Text"));

        // The manager caches a shared string and prints its contents
        //spdlog::info("{}", engine.Resources().LoadText("text/Welcome.txt"));

        scene_ = engine4::SceneSerialiser::FromJson(
            engine.FileSystem().ReadText("assets/Scenes/Example.json"));

  //      //You could also load "dirAssets/Sonic.png"
  //      texture = engine.Resources().LoadTexture("zipAssets/Textures/Omori_Sprite.png");
		//floortexture = engine.Resources().LoadTexture("zipAssets/Textures/floorTex.jpg");

  //      previousTime_ = currentTime_ = 0.0f;

  //      player_.AddComponent<engine4::Transform>();

  //      auto* playerTransform = player_.GetComponent<engine4::Transform>();

  //      playerTransform->SetScale({ 48.0f, 48.0f });

  //      playerController_ = player_.AddComponent<engine4game::PlayerController>();

  //      auto* playerCollider = player_.AddComponent<engine4game::CollisionComponent>();

  //      playerCollider->size = { 48.0f, 48.0f };

  //      auto* playerPhysics = player_.AddComponent<engine4::PhysicsComponent>();

  //      playerPhysics->bodyType = b2_dynamicBody;
  //      playerPhysics->density = 1.0f;
  //      playerPhysics->friction = 0.3f;
  //      playerPhysics->fixedRotation = true;

  //      player_.Start();

  //      physicsSystem_.CreateBoxBody(
  //          *playerPhysics,
  //          b2Vec2(playerTransform->GetPosition().x, playerTransform->GetPosition().y), 
  //          b2Vec2(playerCollider->size.x, playerCollider->size.y)
  //      );

  //      floor_.AddComponent<engine4::Transform>();

  //      auto* floorTransform = floor_.GetComponent<engine4::Transform>();

  //      floorTransform->SetPosition({ 0.0f, 300.0f });
		//floorTransform->SetScale({ 640.0f, 128.0f });

  //      auto* floorCollider = floor_.AddComponent<engine4game::CollisionComponent>();

  //      floorCollider->size = { 640.0f, 128.0f };

  //      auto* floorPhysics = floor_.AddComponent<engine4::PhysicsComponent>();

  //      floorPhysics->bodyType = b2_staticBody;

  //      floor_.Start();

  //      physicsSystem_.CreateBoxBody(
  //          *floorPhysics,
  //         b2Vec2(floorTransform->GetPosition().x, floorTransform->GetPosition().y),
  //         b2Vec2(floorCollider->size.x, floorCollider->size.y)
  //      );

        if (!engine4game::TestGameObject())
//            LOG_WARN("Some GameObject tests failed.");

        return true;
    }

    void DemoGame::FixedUpdate(engine4::Engine&, float seconds)
    {
        previousTime_ = currentTime_;
        currentTime_ += seconds;

        input_.Update();

        bool up = input_.IsKeyDown(engine4::Key::Space);
        bool down = input_.IsKeyDown(engine4::Key::Down);
        bool left = input_.IsKeyDown(engine4::Key::Left);
        bool right = input_.IsKeyDown(engine4::Key::Right);

        playerController_->SetMovementInput(up, down, left, right);

        player_.Update(seconds);

        physicsSystem_.Update(seconds);

        auto* playerTransform = player_.GetComponent<engine4::Transform>();
        auto* playerPhysics = player_.GetComponent<engine4::PhysicsComponent>();
        auto* playerCollider = player_.GetComponent<engine4game::CollisionComponent>();

        if (playerTransform && playerPhysics && playerCollider)
        {
            physicsSystem_.SynchroniseTransform(
                *playerPhysics,
                *playerTransform,
                b2Vec2(playerCollider->size.x, playerCollider->size.y)
            );
        }

        floor_.Update(seconds);

        std::vector<engine4::GameObject*> objects = {&player_, &floor_};

        collisionSystem_.Update(objects);
    }

    void DemoGame::Render(engine4::Engine& engine)
    {
        engine.Graphics().Clear(173, 216, 230);

        if (texture)
        {
            auto* transform = player_.GetComponent<engine4::Transform>();

            if (transform)
            {
                engine4::Vector2 position = transform->GetPosition();
				engine4::Vector2 scale = transform->GetScale();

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
            auto* transform = floor_.GetComponent<engine4::Transform>();

            if (transform)
            {
                engine4::Vector2 position = transform->GetPosition();
                engine4::Vector2 scale = transform->GetScale();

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

        RenderImGui(engine);
    }

    void DemoGame::RenderImGui(engine4::Engine& engine)
    {
        ImGui::Begin("My First Window");

        ImGui::Text("Hello :)");

        if (ImGui::Button("Click Me"))
        {
//            LOG_ENGINE_INFO("Click!");
        }


        ImGui::End();
    }


    void DemoGame::Stop(engine4::Engine& engine) {
        engine.FileSystem().Unmount("text");
        engine.FileSystem().Unmount("dirAssets");
        engine.FileSystem().Unmount("zipAssets");
    }

}
