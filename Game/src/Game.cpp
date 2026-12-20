#include "Engine4game/Game.h"

#include <Engine4/Engine.h>
#include <Engine4/Renderer.h>
#include <Engine4/Input.h>

#include "Engine4/SceneSerialiser.h"

#include <Engine4/ResourceManager.h>
#include <Engine4/VFS.h>
#include <Engine4/DFS.h>
#include <Engine4/ZFS.h>
#include <Engine4/AudioSystem.h>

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
        files.Mount("audio", std::make_unique<engine4::ZFS>(archive, "Resources/Audio"));
        files.Mount("scenes", std::make_unique<engine4::ZFS>(archive, "Resources/Scenes"));
        files.Mount("textures", std::make_unique<engine4::ZFS>(archive, "Resources/Texures"));

        files.CreateDirectory("dirAssets/Saves");
        files.Mount("saved", std::make_unique<engine4::DFS>(engine.BasePath() / "Resources" / "Saves"));

        engine.Audio().LoadSound(engine.FileSystem(), "audio/jump.wav");
        engine.Audio().LoadSound(engine.FileSystem(), "audio/shoot.wav");
        engine.Audio().LoadSound(engine.FileSystem(), "audio/loopTrack.wav");
        engine.Audio().SetMasterVolume(0.25f);

        engine4game::RegisterGameComponents();
        currentLevel = "scenes/Level1.json";
        scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText(currentLevel));
        scene_.InitialisePhysics(physicsSystem_);
        scene_.Start();

        const auto checkpointPath = engine.BasePath() / "Resources" / "Saves" / "Checkpoint.json";

        if (std::filesystem::exists(checkpointPath))
            std::filesystem::remove(checkpointPath);

        activeCheckpointNumber = 0;

        std::cout << "Loaded " << scene_.Name() << " (" << scene_.Objects().size()
            << " objects). WASD: move; Space: K; L: load save; Esc: quit." << std::endl;

        engine.Graphics().SetCamera(&camera);
        camera.SetZoom(1.0f);

        engine.Audio().PlaySound("audio/loopTrack.wav", 0.5f, true);

        return true;
    }

    void DemoGame::FixedUpdate(engine4::Engine& engine, float seconds)
    {
        HandleInput(engine);

        scene_.FixedUpdate(engine, seconds);

		scene_.UpdatePhysics(physicsSystem_, seconds);

        engine4game::CheckpointComponent* activatedCheckpoint = nullptr;

        for (auto& [physicsA, physicsB] : physicsSystem_.GetContactEvents())
        {
            bool enemyKilled = false;

            auto& objectA = physicsA->Owner();
            auto& objectB = physicsB->Owner();

            if (scene_.IsPendingRemoval(objectA) || scene_.IsPendingRemoval(objectB))
                continue;

            auto* playerA = objectA.GetComponent<engine4game::PlayerController>();
            auto* playerB = objectB.GetComponent<engine4game::PlayerController>();

            auto* spriteA = objectA.GetComponent<engine4::SpriteComponent>();
            auto* spriteB = objectB.GetComponent<engine4::SpriteComponent>();

            auto* projectileA = objectA.GetComponent<engine4game::ProjectileComponent>();
            auto* projectileB = objectB.GetComponent<engine4game::ProjectileComponent>();

            auto* checkpointA = objectA.GetComponent<engine4game::CheckpointComponent>();
            auto* checkpointB = objectB.GetComponent<engine4game::CheckpointComponent>();

            auto* checkpoint = playerA ? checkpointB : playerB ? checkpointA : nullptr;

            auto* enemyA = objectA.GetComponent<engine4game::EnemyComponent>();
            auto* enemyB = objectB.GetComponent<engine4game::EnemyComponent>();

            auto* transformA = objectA.GetComponent<engine4::Transform>();
            auto* transformB = objectB.GetComponent<engine4::Transform>();

            if (checkpoint && checkpoint->GetCheckpointNumber() != activeCheckpointNumber)
                activatedCheckpoint = checkpoint;

            if (playerA && enemyB && transformA && transformB && spriteA && spriteB)
            {
                if (transformA->GetPosition().y + spriteA->GetSize().y <= transformB->GetPosition().y + 5.0f)
                {
                    scene_.DestroyObject(objectB);
                    enemyKilled = true;
                }
            }

            if (playerB && enemyA && transformA && transformB && spriteA && spriteB)
            {
                if (transformB->GetPosition().y + spriteB->GetSize().y <= transformA->GetPosition().y + 5.0f)
                {
                    scene_.DestroyObject(objectA);
                    enemyKilled = true;
                }
            }

            auto* healthA = objectA.GetComponent<engine4game::HealthComponent>();
            auto* healthB = objectB.GetComponent<engine4game::HealthComponent>();

            auto* damageA = objectA.GetComponent<engine4game::DamageComponent>();
            auto* damageB = objectB.GetComponent<engine4game::DamageComponent>();

            if (projectileA || projectileB)
            {
                if (projectileA)
                {
                    auto* healthB = objectB.GetComponent<engine4game::HealthComponent>();
                    auto* damageA = objectA.GetComponent<engine4game::DamageComponent>();

                    if (healthB && damageA && !projectileA->IsObjectThatFired(objectB))
                    {
                        healthB->TakeDamage(damageA->GetDamage());
                        LOG_INFO("Projectile hit {}. Health: {}", objectB.GetName(), healthB->GetHealth());
                        scene_.DestroyObject(objectA);

                        if (healthB->GetHealth() <= 0)
                            scene_.DestroyObject(objectB);
                    }
                }

                if (projectileB)
                {
                    auto* healthA = objectA.GetComponent<engine4game::HealthComponent>();
                    auto* damageB = objectB.GetComponent<engine4game::DamageComponent>();

                    if (healthA && damageB && !projectileB->IsObjectThatFired(objectA))
                    {
                        healthA->TakeDamage(damageB->GetDamage());
                        LOG_INFO("Projectile hit {}. Health: {}", objectA.GetName(), healthA->GetHealth());
                        scene_.DestroyObject(objectB);

                        if (healthA->GetHealth() <= 0)
                            scene_.DestroyObject(objectA);
                    }
                }

                continue;
            }

            if (!enemyKilled && healthA && damageB)
            {
                healthA->TakeDamage(damageB->GetDamage());
                LOG_WARN("Object A took damage. Health: {}", healthA->GetHealth());
            }

            if (!enemyKilled && healthB && damageA)
            {
                healthB->TakeDamage(damageA->GetDamage());
                LOG_WARN("Object B took damage. Health: {}", healthB->GetHealth());
            }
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

        for (auto& object : scene_.Objects())
        {
            auto* projectile = object->GetComponent<engine4game::ProjectileComponent>();
            auto* transform = object->GetComponent<engine4::Transform>();

            if (projectile && transform && (projectile->OverMaxDistance(transform->World().position)))
                scene_.DestroyObject(*object);
        }

        scene_.ProcessPendingObjectRemovals(physicsSystem_);

        auto& player = scene_.Objects()[0];

        auto* transform = player->GetComponent<engine4::Transform>();
        auto* health = player->GetComponent<engine4game::HealthComponent>();

        if (transform)
        {
            camera.CameraFollow(*transform);
        }

        if (health && transform && (health->GetHealth() <= 0 || transform->GetPosition().y > 400))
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
                scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText(currentLevel));
                activeCheckpointNumber = 0;
                LOG_INFO("Reloaded Level {}", currentLevel);
            }

            scene_.InitialisePhysics(physicsSystem_);
            scene_.Start();
        }
    }

    void DemoGame::HandleInput(engine4::Engine& engine)
    {
        auto& input = engine.InputSystem();

        if (input.IsKeyDown(engine4::Key::Escape)) engine.Quit();

        bool up = input.IsKeyDown(engine4::Key::Space);
        bool down = input.IsKeyDown(engine4::Key::S);
        bool left = input.IsKeyDown(engine4::Key::A);
        bool right = input.IsKeyDown(engine4::Key::D);

        auto* playerController = scene_.GetComponent<engine4game::PlayerController>();

        if (playerController)
        {
            playerController->SetMovementInput(up, down, left, right);
        }

        if (input.IsKeyPressed(engine4::Key::F))
        {
            auto* playerController = scene_.GetComponent<engine4game::PlayerController>();

            if (playerController)
            {
                auto& player = playerController->Owner();

                auto* playerTransform = player.GetComponent<engine4::Transform>();
                auto* playerSprite = player.GetComponent<engine4::SpriteComponent>();

                if (playerTransform && playerSprite)
                {
                    auto& projectile = scene_.CreateObject("Projectile");
                    projectile.SetParent(&player);

                    auto* transform = projectile.AddComponent<engine4::Transform>();
                    transform->SetPosition(playerSprite->GetSize().x, playerSprite->GetSize().y * 0.5f);

                    auto* sprite = projectile.AddComponent<engine4::SpriteComponent>();
                    sprite->texturePath = "zipAssets/Textures/ProjectileTex.png";
                    sprite->size = { 16.0f, 16.0f };
                    sprite->layer = 2;

                    auto* physics = projectile.AddComponent<engine4::PhysicsComponent>();
                    physics->bodyType = b2_dynamicBody;
                    physics->density = 0.1f;
                    physics->friction = 0.0f;
                    physics->restitution = 0.0f;
                    physics->fixedRotation = false;

                    auto* damage = projectile.AddComponent<engine4game::DamageComponent>();
                    damage->SetDamage(25.0f);

                    auto* projectileComponent = projectile.AddComponent<engine4game::ProjectileComponent>();
                    projectileComponent->Initialise(transform->World().position, &player, 500.0f);

                    auto world = transform->World();

                    physicsSystem_.CreateBoxBody(*physics, b2Vec2(world.position.x, world.position.y), b2Vec2(sprite->GetSize().x * world.scale.x, sprite->GetSize().y * world.scale.y));

                    physicsSystem_.SetVelocity(*physics, b2Vec2(300.0f, 0.0f));

                    engine.Audio().PlaySound("audio/shoot.wav", 0.5f);
                }
            }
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
            scene_.Start();

            std::cout << "Reloaded saved scene\n";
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
        ImGui::Begin("Game Engine Demo");

        ImGui::Text("Hello :)");

        if (ImGui::Button("Level 1"))
        {
            physicsSystem_.ClearContactEvents();
            scene_.ShutdownPhysics(physicsSystem_);

            scene_ = engine4::Scene{};

            engine.Resources().Clear();

            activeCheckpointNumber = 0;

            const auto checkpointPath = engine.BasePath() / "Resources" / "Saves" / "Checkpoint.json";

            if (std::filesystem::exists(checkpointPath))
                std::filesystem::remove(checkpointPath);

            engine4game::RegisterGameComponents();

            currentLevel = "scenes/Level1.json";
            scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText(currentLevel));

            scene_.InitialisePhysics(physicsSystem_);
            scene_.Start();

            LOG_INFO("Loaded Level 1");
        }

        if (ImGui::Button("Level 2"))
        {
            physicsSystem_.ClearContactEvents();
            scene_.ShutdownPhysics(physicsSystem_);

            scene_ = engine4::Scene{};

            engine.Resources().Clear();

            activeCheckpointNumber = 0;

            const auto checkpointPath = engine.BasePath() / "Resources" / "Saves" / "Checkpoint.json";

            if (std::filesystem::exists(checkpointPath))
                std::filesystem::remove(checkpointPath);

            engine4game::RegisterGameComponents();

            currentLevel = "scenes/Level2.json";
            scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText(currentLevel));

            scene_.InitialisePhysics(physicsSystem_);
            scene_.Start();

            LOG_INFO("Loaded Level 2");
        }

        if (ImGui::Button("Spawn Enemy"))
        {
            auto* playerController = scene_.GetComponent<engine4game::PlayerController>();

            if (playerController)
            {
                auto& player = playerController->Owner();

                auto* playerTransform = player.GetComponent<engine4::Transform>();

                if (playerTransform)
                {
                    auto& enemy = scene_.CreateObject("Enemy");

                    auto* transform = enemy.AddComponent<engine4::Transform>();
                    transform->SetPosition(playerTransform->GetPosition().x + 100.0f, playerTransform->GetPosition().y - 150.0f);

                    auto* sprite = enemy.AddComponent<engine4::SpriteComponent>();
                    sprite->texturePath = "zipAssets/Textures/EnemyTex.tif";
                    sprite->size = { 50.0f, 70.0f };
                    sprite->layer = 0;

                    auto* physics = enemy.AddComponent<engine4::PhysicsComponent>();
                    physics->bodyType = b2BodyType::b2_dynamicBody;
                    physics->density = 1.0f;
                    physics->friction = 0.3f;
                    physics->restitution = 0.0f;
                    physics->fixedRotation = false;

                    auto* health = enemy.AddComponent<engine4game::HealthComponent>();
                    health->SetHealth(50.0f);

                    auto* damage = enemy.AddComponent<engine4game::DamageComponent>();
                    damage->SetDamage(30.0f);

                    auto* enemyComponent = enemy.AddComponent<engine4game::EnemyComponent>();
                    enemyComponent->SetEnemyID(nextEnemyID++);

                    physicsSystem_.CreateBoxBody(*physics, b2Vec2(transform->GetPosition().x, transform->GetPosition().y), b2Vec2(sprite->GetSize().x, sprite->GetSize().y));

                    LOG_INFO("Spawned enemy with ID {}", nextEnemyID - 1);
                }
            }

        }

        if (ImGui::Button("Clear Projectiles"))
        {
            for (int i = 0; i < scene_.Objects().size(); i++)
            {
                if (scene_.Objects()[i].get()->GetName() == std::string("Projectile"))
                {
                    scene_.DestroyObject(*scene_.Objects()[i]);
                }
            }
        }

        ImGui::End();
    }

    void DemoGame::Stop(engine4::Engine& engine) {
        physicsSystem_.ClearContactEvents();
        scene_.ShutdownPhysics(physicsSystem_);

        scene_ = engine4::Scene{}; // Release components and textures before clearing resources.
        engine.Resources().Clear();

        engine.FileSystem().Unmount("dirAssets");
        engine.FileSystem().Unmount("zipAssets");
        engine.FileSystem().Unmount("saved");
        engine.FileSystem().Unmount("audio");
        engine.FileSystem().Unmount("scenes");
        engine.FileSystem().Unmount("textures");
    }

}
