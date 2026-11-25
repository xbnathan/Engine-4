#include "Engine4game/Game.h"

#include <Engine4/Engine.h>
#include <Engine4/Renderer.h>
#include <Engine4/Texture.h>
#include "Engine4/GameObject.h"
#include "Engine4/Transform.h"
#include "Engine4/PhysicsComponent.h"
#include "Engine4/Sprite.h"

#include "Engine4/SceneSerialiser.h"

#include <Engine4/ResourceManager.h>
#include <Engine4/VFS.h>
#include <Engine4/DFS.h>
#include <Engine4/ZFS.h>

#include "../Components/PlayerController.h"
#include "../Components/CollisionComponent.h"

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
#include <Log.h>
#include <nlohmann/json.hpp>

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

        files.CreateDirectory("dirAssets/Saves");
        files.Mount("saved", std::make_unique<engine4::DFS>(engine.BasePath() / "Resources" / "Saves"));

        // The manager caches a shared string and prints its contents
        //spdlog::info("{}", engine.Resources().LoadText("text/Welcome.txt"));

        engine4::SceneSerialiser::RegisterComponent("PlayerController",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                object.AddComponent<engine4game::PlayerController>();
            },
            [](const engine4::GameObject& object)
            {
                return nlohmann::json::object();
            }
        );

        scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText("zipAssets/Scenes/Example.json"));

		scene_.InitialisePhysics(physicsSystem_);

        std::cout << "Loaded " << scene_.Name() << " (" << scene_.Objects().size()
            << " objects). WASD: move; Space: K; L: load save; Esc: quit." << std::endl;

        engine.Graphics().SetCamera(&camera);
        camera.SetZoom(1.0f);

        return true;
    }

    void DemoGame::FixedUpdate(engine4::Engine& engine, float seconds)
    {
        input.Update();

        if (input.IsKeyDown(engine4::Key::Escape)) engine.Quit();

        bool up = input.IsKeyDown(engine4::Key::Space);
        bool down = input.IsKeyDown(engine4::Key::Down);
        bool left = input.IsKeyDown(engine4::Key::Left);
        bool right = input.IsKeyDown(engine4::Key::Right);

        auto* playerController = scene_.GetComponent<engine4game::PlayerController>();

        if (playerController)
        {
            playerController->SetMovementInput(up, down, left, right);
        }
        
        for (const auto& object : scene_.Objects())
        {
            auto* transform = object->GetComponent<engine4::Transform>();

            auto* physics = object->GetComponent<engine4::PhysicsComponent>();

            //auto* collider = object->GetComponent<engine4game::CollisionComponent>();

            if (!transform || !physics)
                continue;

            physicsSystem_.SynchroniseTransform(*physics, *transform, b2Vec2(transform->GetScale().x, transform->GetScale().y));
        }

        if (input.IsKeyPressed(engine4::Key::K)) {
            const auto path = engine.BasePath() / "Resources" / "Saves" / "SavedScene.json";
            engine4::SceneSerialiser::Save(scene_, path);
            std::cout << "Saved scene to " << path << '\n';
        }

        if (input.IsKeyPressed(engine4::Key::L) && engine.FileSystem().Exists("saved/SavedScene.json"))
        {
            scene_.ShutdownPhysics(physicsSystem_);

            scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText("saved/SavedScene.json"));

            scene_.InitialisePhysics(physicsSystem_);

            std::cout << "Reloaded saved scene\n";
        }

        scene_.FixedUpdate(engine, seconds);

		scene_.UpdatePhysics(physicsSystem_, seconds);

        auto& player = scene_.Objects()[0];

        auto* transform = player->GetComponent<engine4::Transform>();

        auto& child = scene_.Objects()[1];

        auto* transform2 = child->GetComponent<engine4::Transform>();

        if (transform)
        {
            camera.CameraFollow(*transform);
        }

        if (counter < 100000000000)
        {
            counter++;
            LOG_TRACE("The child objects position x is {}", transform2->GetPosition().x);
            LOG_TRACE("The child objects position y is {}", transform2->GetPosition().y);
            LOG_WARN("The parents objects position x is {}", transform->GetPosition().x);
            LOG_WARN("The parents objects position y is {}", transform->GetPosition().y);
        }
        else if (counter > 100000000000)
            counter = 0;
    }

    void DemoGame::Render(engine4::Engine& engine)
    {
        engine.Graphics().Clear(173, 216, 230);

		scene_.Render(engine);

        RenderImGui(engine);
    }

    void DemoGame::RenderImGui(engine4::Engine& engine)
    {
        ImGui::Begin("My First Window");

        ImGui::Text("Hello :)");

        if (ImGui::Button("Click Me"))
        {
            LOG_ENGINE_INFO("Click!");
        }


        ImGui::End();
    }


    void DemoGame::Stop(engine4::Engine& engine) {
        scene_.ShutdownPhysics(physicsSystem_);

        scene_ = engine4::Scene{}; // Release components and textures before clearing resources.
        engine.Resources().Clear();

        engine.FileSystem().Unmount("text");
        engine.FileSystem().Unmount("dirAssets");
        engine.FileSystem().Unmount("zipAssets");
        engine.FileSystem().Unmount("saved");
    }

}
