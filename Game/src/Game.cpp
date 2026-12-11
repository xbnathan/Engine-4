#include "Engine4game/Game.h"

#include <Engine4/Engine.h>
#include <Engine4/Renderer.h>
#include <Engine4/Input.h>

#include "Engine4/SceneSerialiser.h"

#include <Engine4/ResourceManager.h>
#include <Engine4/VFS.h>
#include <Engine4/DFS.h>
#include <Engine4/ZFS.h>

#include "ComponentRegister.cpp"

#include <iostream>
#include <Log.h>
#include <imgui.h>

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

        engine4game::RegisterGameComponents();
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
        auto& input = engine.InputSystem();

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

        if (input.IsKeyPressed(engine4::Key::K)) {
            const auto path = engine.BasePath() / "Resources" / "Saves" / "SavedScene.json";
            auto* playerTransform = scene_.Objects()[0]->GetComponent<engine4::Transform>();
            engine4game::RegisterGameComponents();
            LOG_WARN("BEFORE SAVE: X={}, Y={}", playerTransform->Position.x, playerTransform->Position.y);
            engine4::SceneSerialiser::Save(scene_, path);
            LOG_WARN("AFTER SAVE: X={}, Y={}", playerTransform->Position.x, playerTransform->Position.y);
            std::cout << "Saved scene to " << path << '\n';
        }

        if (input.IsKeyPressed(engine4::Key::L) && engine.FileSystem().Exists("saved/SavedScene.json"))
        {
            physicsSystem_.ClearContactEvents();
            scene_.ShutdownPhysics(physicsSystem_);

            engine4game::RegisterGameComponents();

            scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText("saved/SavedScene.json"));

            scene_.InitialisePhysics(physicsSystem_);

            std::cout << "Reloaded saved scene\n";
        }

        scene_.FixedUpdate(engine, seconds);

		scene_.UpdatePhysics(physicsSystem_, seconds);

        engine4game::CheckpointComponent* activatedCheckpoint = nullptr;

        for (auto& [physicsA, physicsB] : physicsSystem_.GetContactEvents())
        {
            auto& objectA = physicsA->Owner();
            auto& objectB = physicsB->Owner();

            auto* healthA = objectA.GetComponent<engine4game::HealthComponent>();
            auto* healthB = objectB.GetComponent<engine4game::HealthComponent>();

            auto* damageA = objectA.GetComponent<engine4game::DamageComponent>();
            auto* damageB = objectB.GetComponent<engine4game::DamageComponent>();

            if (healthA && damageB)
            {
                healthA->TakeDamage(damageB->GetDamage());
                LOG_WARN("Object A took damage. Health: {}", healthA->GetHealth());
            }

            if (healthB && damageA)
            {
                healthB->TakeDamage(damageA->GetDamage());
                LOG_WARN("Object B took damage. Health: {}", healthB->GetHealth());
            }

            auto* playerA = objectA.GetComponent<engine4game::PlayerController>();
            auto* playerB = objectB.GetComponent<engine4game::PlayerController>();

            auto* checkpointA = objectA.GetComponent<engine4game::CheckpointComponent>();
            auto* checkpointB = objectB.GetComponent<engine4game::CheckpointComponent>();

            auto* checkpoint = playerA ? checkpointB : playerB ? checkpointA : nullptr;

            if (checkpoint && checkpoint->GetCheckpointNumber() != activeCheckpointNumber)
                activatedCheckpoint = checkpoint;
        }

        if (activatedCheckpoint)
        {
            activeCheckpointNumber = activatedCheckpoint->GetCheckpointNumber();

            const auto path = engine.BasePath() / "Resources" / "Saves" / "Checkpoint.json";
            std::filesystem::create_directories(path.parent_path());

            engine4game::RegisterGameComponents();
            engine4::SceneSerialiser::Save(scene_, path);

            LOG_INFO("Checkpoint {} activated", activeCheckpointNumber);
        }

        auto& player = scene_.Objects()[0];

        auto* transform = player->GetComponent<engine4::Transform>();
        auto* health = player->GetComponent<engine4game::HealthComponent>();

        if (transform)
        {
            camera.CameraFollow(*transform);
        }

        if (health->GetHealth() <= 0 || transform->GetPosition().y > 400)
        {
            physicsSystem_.ClearContactEvents();
            scene_.ShutdownPhysics(physicsSystem_);

            engine4game::RegisterGameComponents();

            if (engine.FileSystem().Exists("saved/Checkpoint.json"))
            {
                scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText("saved/Checkpoint.json"));
                LOG_INFO("Reloaded checkpoint {}", activeCheckpointNumber);
            }
            else
            {
                scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText("zipAssets/Scenes/Example.json"));
                activeCheckpointNumber = 0;
                LOG_INFO("Reloaded original level");
            }

            scene_.InitialisePhysics(physicsSystem_);
        }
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
        physicsSystem_.ClearContactEvents();
        scene_.ShutdownPhysics(physicsSystem_);

        scene_ = engine4::Scene{}; // Release components and textures before clearing resources.
        engine.Resources().Clear();

        engine.FileSystem().Unmount("text");
        engine.FileSystem().Unmount("dirAssets");
        engine.FileSystem().Unmount("zipAssets");
        engine.FileSystem().Unmount("saved");
    }

}
