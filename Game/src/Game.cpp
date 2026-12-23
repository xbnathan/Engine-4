#include "Engine4game/Game.h"

#include <Engine4/Input.h>

#include <Engine4/Rendering/ResourceManager.h>
#include <Engine4/FileSystems/VFS.h>
#include <Engine4/FileSystems/DFS.h>
#include <Engine4/FileSystems/ZFS.h>
#include <Engine4/Debug/Console.h>

#include "ComponentRegister.cpp"

#include <Log.h>
#include <imgui.h>


namespace engine4game
{
    DemoGame::DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept {}
    
    void DestroyLoadedProjectiles(engine4::Scene& scene)
    {
        for (auto& object : scene.Objects())
        {
            if (object->GetName() == "Projectile")
                scene.DestroyObject(*object);
        }
    }

    bool DemoGame::Start(engine4::Engine& engine)
    {
        // get engine's file system and locate resource archive
        auto& files = engine.FileSystem();
        const auto archive = engine.BasePath() / "Resources.zip";

        // Mount names are virtual. The two arguments below identify a zip on disk and a root folder inside the zip.
        files.Mount("zipAssets", std::make_unique<engine4::ZFS>(archive, "Resources"));
        // The same interface can point at ordinary files instead of an archive.
        files.Mount("dirAssets", std::make_unique<engine4::DFS>(engine.BasePath() / "Resources"));
        // Choose a deeper zip root to give those files a shorter virtual path.
        files.Mount("audio", std::make_unique<engine4::ZFS>(archive, "Resources/Audio"));
        files.Mount("scenes", std::make_unique<engine4::ZFS>(archive, "Resources/Scenes"));
        files.Mount("textures", std::make_unique<engine4::ZFS>(archive, "Resources/Textures"));

        // create and mount directory used to store saved files
        files.CreateDirectory("dirAssets/Saves");
        files.Mount("saved", std::make_unique<engine4::DFS>(engine.BasePath() / "Resources" / "Saves"));

        // load sounds used by game
        engine.Audio().LoadSound(engine.FileSystem(), "audio/jump.wav");
        engine.Audio().LoadSound(engine.FileSystem(), "audio/shoot.wav");
        engine.Audio().LoadSound(engine.FileSystem(), "audio/loopTrack.wav");
        engine.Audio().SetMasterVolume(0.25f);

        // register custom components so they can be loaded/saved from scene files
        engine4game::RegisterGameComponents();

        currentLevel = "scenes/Level1.json";
        scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText(currentLevel));
        scene_.InitialisePhysics(physicsSystem_);
        scene_.Start();

        // remove any previous left over checkpoints
        const auto checkpointPath = engine.BasePath() / "Resources" / "Saves" / "Checkpoint.json";

        if (std::filesystem::exists(checkpointPath))
            std::filesystem::remove(checkpointPath);

        activeCheckpointNumber = 0;

        // set up camera
        engine.Graphics().SetCamera(&camera);
        camera.SetZoom(1.0f);

        // background track
        engine.Audio().PlaySound("audio/loopTrack.wav", 0.5f, true);

        return true;
    }

    void DemoGame::FixedUpdate(engine4::Engine& engine, float seconds)
    {
        // handle player input and update scene
        HandleInput(engine);

        scene_.FixedUpdate(engine, seconds);
        scene_.UpdatePhysics(physicsSystem_, seconds);

        engine4game::CheckpointComponent* activatedCheckpoint = nullptr;

        // update ground contact using current physics contacts
        for (auto& object : scene_.Objects())
        {
            auto* player = object->GetComponent<engine4game::PlayerController>();
            auto* playerPhysics = object->GetComponent<engine4::PhysicsComponent>();

            if (!player || !playerPhysics || !b2Body_IsValid(playerPhysics->bodyId))
                continue;

            player->ClearGroundContacts();

            auto contacts = physicsSystem_.GetContactData(*playerPhysics);

            for (auto& contact : contacts)
            {
                auto bodyA = b2Shape_GetBody(contact.shapeIdA);
                auto bodyB = b2Shape_GetBody(contact.shapeIdB);

                auto* physicsA = static_cast<engine4::PhysicsComponent*>(b2Body_GetUserData(bodyA));
                auto* physicsB = static_cast<engine4::PhysicsComponent*>(b2Body_GetUserData(bodyB));

                if (!physicsA || !physicsB)
                    continue;

                // determine whether contact is ground
                b2Vec2 normal = contact.manifold.normal;

                if (physicsA == playerPhysics)
                    normal = { -normal.x, -normal.y };
                else if (physicsB != playerPhysics)
                    continue;

                if (contact.manifold.pointCount > 0 && normal.y < -0.5f)
                    player->AddGroundContact(physicsA == playerPhysics ? physicsB : physicsA);
            }
        }

        // check all collisions from physics system
        for (auto& [physicsA, physicsB] : physicsSystem_.GetContactEvents())
        {
            bool enemyKilled = false;

            auto& objectA = physicsA->Owner();
            auto& objectB = physicsB->Owner();

            // skip collisions with objects waiting for removal
            if (scene_.IsPendingRemoval(objectA) || scene_.IsPendingRemoval(objectB))
                continue;

            // get components needed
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

            // check whether player has reached new checkpoint
            if (checkpoint && checkpoint->GetCheckpointNumber() != activeCheckpointNumber)
                activatedCheckpoint = checkpoint;

            // check whether player has landed on enemy
            if (playerA && enemyB && transformA && transformB && spriteA && spriteB)
            {
                if (transformA->GetPosition().y + spriteA->GetSize().y <= transformB->GetPosition().y + 5.0f)
                {
                    scene_.DestroyObject(objectB);
                    enemyKilled = true;
                }
            }

            // check same collision from opposite object order
            if (playerB && enemyA && transformA && transformB && spriteA && spriteB)
            {
                if (transformB->GetPosition().y + spriteB->GetSize().y <= transformA->GetPosition().y + 5.0f)
                {
                    scene_.DestroyObject(objectA);
                    enemyKilled = true;
                }
            }

            // get health and damage components
            auto* healthA = objectA.GetComponent<engine4game::HealthComponent>();
            auto* healthB = objectB.GetComponent<engine4game::HealthComponent>();

            auto* damageA = objectA.GetComponent<engine4game::DamageComponent>();
            auto* damageB = objectB.GetComponent<engine4game::DamageComponent>();

            // handle projectile collisions separately
            if (projectileA || projectileB)
            {
                // check whether first object is projectile
                if (projectileA)
                {
                    auto* healthB = objectB.GetComponent<engine4game::HealthComponent>();
                    auto* damageA = objectA.GetComponent<engine4game::DamageComponent>();

                    // damage other object if it wasn't one who fired it
                    if (healthB && damageA && !projectileA->IsObjectThatFired(objectB))
                    {
                        healthB->TakeDamage(damageA->GetDamage());
                        LOG_INFO("Projectile hit {}. Health: {}", objectB.GetName(), healthB->GetHealth());
                        scene_.DestroyObject(objectA);

                        // delete object if health is empty
                        if (healthB->GetHealth() <= 0)
                            scene_.DestroyObject(objectB);
                    }
                }

                // same checks but for other object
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

            // apply damage when neither object is killed by jumping on enemy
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

        // save scene when new checkpoint is activated
        if (activatedCheckpoint)
        {
            activeCheckpointNumber = activatedCheckpoint->GetCheckpointNumber();

            const auto path = engine.BasePath() / "Resources" / "Saves" / "Checkpoint.json";
            std::filesystem::create_directories(path.parent_path());

            engine4::SceneSerialiser::Save(scene_, path);

            LOG_INFO("Checkpoint {} activated", activeCheckpointNumber);
        }

        // remove projectiles that have travelled beyond max distance
        for (auto& object : scene_.Objects())
        {
            auto* projectile = object->GetComponent<engine4game::ProjectileComponent>();
            auto* transform = object->GetComponent<engine4::Transform>();

            if (projectile && transform && (projectile->OverMaxDistance(transform->World().position)))
                scene_.DestroyObject(*object);
        }

        // process queued removals after checking collisions
        scene_.ProcessPendingObjectRemovals(physicsSystem_);

        auto& player = scene_.Objects()[0];

        auto* transform = player->GetComponent<engine4::Transform>();
        auto* health = player->GetComponent<engine4game::HealthComponent>();

        // keep camera following player
        if (transform)
        {
            camera.CameraFollow(*transform);
        }

        // reload last checkpoint or current level if player dies
        if (health && transform && (health->GetHealth() <= 0 || transform->GetPosition().y > 400))
        {
            physicsSystem_.ClearContactEvents();
            scene_.ShutdownPhysics(physicsSystem_);

            engine.Audio().StopAll();

            // load saved checkpoint if one exists
            if (engine.FileSystem().Exists("saved/Checkpoint.json"))
            {
                scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText("saved/Checkpoint.json"));
                DestroyLoadedProjectiles(scene_);
                LOG_INFO("Reloaded checkpoint {}", activeCheckpointNumber);
            }
            else
            {
                // otherwise reload current level
                scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText(currentLevel));
                activeCheckpointNumber = 0;
                LOG_INFO("Reloaded Level {}", currentLevel);
            }

            engine.Audio().PlaySound("audio/loopTrack.wav", 0.5f, true);

            scene_.InitialisePhysics(physicsSystem_);
            scene_.Start();
        }
    }

    void DemoGame::HandleInput(engine4::Engine& engine)
    {
        auto& input = engine.InputSystem();

        // only process gameplay input when ImGui isn't capturing keyboard
        if (!input.IsKeyboardCaptured())
        {

            // quit game using escape
            if (input.IsKeyDown(engine4::Key::Escape)) engine.Quit();

            // read movement keys
            bool up = input.IsKeyDown(engine4::Key::Space);
            bool down = input.IsKeyDown(engine4::Key::S);
            bool left = input.IsKeyDown(engine4::Key::A);
            bool right = input.IsKeyDown(engine4::Key::D);

            // get player's movement component
            auto* playerController = scene_.GetComponent<engine4game::PlayerController>();

            // pass current movement input to player
            if (playerController)
            {
                playerController->SetMovementInput(up, down, left, right);
            }

            // fire projectile using F or left mouse button
            const bool keyboardFire = !input.IsKeyboardCaptured() && input.IsKeyPressed(engine4::Key::F);
            const bool mouseFire = !input.IsMouseCaptured() && input.IsMouseButtonPressed(engine4::MouseButton::Left);

            if (keyboardFire || mouseFire)
            {
                auto* playerController = scene_.GetComponent<engine4game::PlayerController>();

                if (playerController)
                {
                    auto& player = playerController->Owner();

                    // retrieve components needed to create projectile
                    auto* playerTransform = player.GetComponent<engine4::Transform>();
                    auto* playerSprite = player.GetComponent<engine4::SpriteComponent>();

                    if (playerTransform && playerSprite)
                    {
                        // create projectile as child of player
                        auto& projectile = scene_.CreateObject("Projectile");
                        projectile.SetParent(&player);

                        // set projectile position relative to player
                        auto* transform = projectile.AddComponent<engine4::Transform>();
                        transform->SetPosition(playerSprite->GetSize().x, playerSprite->GetSize().y * 0.5f);

                        // add projectile sprite
                        auto* sprite = projectile.AddComponent<engine4::SpriteComponent>();
                        sprite->texturePath = "zipAssets/Textures/ProjectileTex.png";
                        sprite->size = { 16.0f, 16.0f };
                        sprite->layer = 2;

                        // configure projectile physics
                        auto* physics = projectile.AddComponent<engine4::PhysicsComponent>();
                        physics->bodyType = b2_dynamicBody;
                        physics->density = 0.1f;
                        physics->friction = 0.0f;
                        physics->restitution = 0.0f;
                        physics->fixedRotation = false;

                        // set damage dealt
                        auto* damage = projectile.AddComponent<engine4game::DamageComponent>();
                        damage->SetDamage(25.0f);

                        // initialise projectile
                        auto* projectileComponent = projectile.AddComponent<engine4game::ProjectileComponent>();
                        projectileComponent->Initialise(transform->World().position, &player, 500.0f);

                        auto world = transform->World();

                        // create physics body using world position and scaled sprite size
                        physicsSystem_.CreateBoxBody(*physics, b2Vec2(world.position.x, world.position.y), b2Vec2(sprite->GetSize().x * world.scale.x, sprite->GetSize().y * world.scale.y));

                        physicsSystem_.SetVelocity(*physics, b2Vec2(300.0f, 0.0f));

                        // play shooting sound
                        engine.Audio().PlaySound("audio/shoot.wav", 0.5f);
                    }
                }
            }
        }
    }

    void DemoGame::Render(engine4::Engine& engine)
    {
        // render scene and ImGui
        scene_.Render(engine);
        RenderImGui(engine);

        // render debug console and reserve screen space
        engine.Console().Render();
        engine.SetConsoleReservedHeight(engine.Console().GetReservedHeight());
    }

    void DemoGame::RenderImGui(engine4::Engine& engine)
    {
        // begin ImGui
        ImGui::Begin("Game Engine Demo");

        ImGui::Text("Hello :)");

        if (ImGui::Button("Level 1"))
        {
            // clear and shut down physics events
            physicsSystem_.ClearContactEvents();
            scene_.ShutdownPhysics(physicsSystem_);

            // release current scene and objects
            scene_ = engine4::Scene{};

            engine.Resources().Clear();

            engine.Audio().StopAll();

            activeCheckpointNumber = 0;

            // remove any checkpoint save
            const auto checkpointPath = engine.BasePath() / "Resources" / "Saves" / "Checkpoint.json";

            if (std::filesystem::exists(checkpointPath))
                std::filesystem::remove(checkpointPath);

            // load level 1 from file
            currentLevel = "scenes/Level1.json";
            scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText(currentLevel));

            engine.Audio().PlaySound("audio/loopTrack.wav", 0.5f, true);

            // initialise physics and start new scene
            scene_.InitialisePhysics(physicsSystem_);
            scene_.Start();

            LOG_INFO("Loaded Level 1");
        }

        if (ImGui::Button("Level 2"))
        {
            // clear and shut down physics events
            physicsSystem_.ClearContactEvents();
            scene_.ShutdownPhysics(physicsSystem_);

            // release current scene and objects
            scene_ = engine4::Scene{};

            engine.Resources().Clear();

            engine.Audio().StopAll();

            activeCheckpointNumber = 0;

            // remove any checkpoint save
            const auto checkpointPath = engine.BasePath() / "Resources" / "Saves" / "Checkpoint.json";

            if (std::filesystem::exists(checkpointPath))
                std::filesystem::remove(checkpointPath);

            // load level 2 from file
            currentLevel = "scenes/Level2.json";
            scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText(currentLevel));

            engine.Audio().PlaySound("audio/loopTrack.wav", 0.5f, true);

            // initialise physics and start the new scene
            scene_.InitialisePhysics(physicsSystem_);
            scene_.Start();

            LOG_INFO("Loaded Level 2");
        }

        if (ImGui::Button("Spawn Enemy"))
        {
            auto* playerController = scene_.GetComponent<engine4game::PlayerController>();

            if (playerController)
            {
                // get player object and transform
                auto& player = playerController->Owner();
                auto* playerTransform = player.GetComponent<engine4::Transform>();

                if (playerTransform)
                {
                    // create enemy near player
                    auto& enemy = scene_.CreateObject("Enemy");

                    auto* transform = enemy.AddComponent<engine4::Transform>();
                    transform->SetPosition(playerTransform->GetPosition().x + 100.0f, playerTransform->GetPosition().y - 150.0f);

                    // add enemy sprite
                    auto* sprite = enemy.AddComponent<engine4::SpriteComponent>();
                    sprite->texturePath = "zipAssets/Textures/EnemyTex.tif";
                    sprite->size = { 50.0f, 70.0f };
                    sprite->layer = 0;

                    // configure enemy physics body
                    auto* physics = enemy.AddComponent<engine4::PhysicsComponent>();
                    physics->bodyType = b2BodyType::b2_dynamicBody;
                    physics->density = 1.0f;
                    physics->friction = 0.3f;
                    physics->restitution = 0.0f;
                    physics->fixedRotation = false;

                    // give enemy health and contact damage
                    auto* health = enemy.AddComponent<engine4game::HealthComponent>();
                    health->SetHealth(50.0f);

                    auto* damage = enemy.AddComponent<engine4game::DamageComponent>();
                    damage->SetDamage(30.0f);

                    // assign unique ID
                    auto* enemyComponent = enemy.AddComponent<engine4game::EnemyComponent>();
                    enemyComponent->SetEnemyID(nextEnemyID++);

                    // create enemy physics body
                    physicsSystem_.CreateBoxBody(*physics, b2Vec2(transform->GetPosition().x, transform->GetPosition().y), b2Vec2(sprite->GetSize().x, sprite->GetSize().y));

                    LOG_INFO("Spawned enemy with ID {}", nextEnemyID - 1);
                }
            }
        }

        if (ImGui::Button("Save Scene"))
        {
            // set save file path
            const auto path = engine.BasePath() / "Resources" / "Saves" / "SavedScene.json";

            // save current scene
            engine4::SceneSerialiser::Save(scene_, path);

            LOG_INFO("Saved scene to {}", path.string());
        }

        if (ImGui::Button("Load Scene"))
        {
            if (engine.FileSystem().Exists("saved/SavedScene.json"))
            {
                // clear and shut down physics events
                physicsSystem_.ClearContactEvents();
                scene_.ShutdownPhysics(physicsSystem_);

                engine.Audio().StopAll();

                // load saved scene
                scene_ = engine4::SceneSerialiser::FromJson(engine.FileSystem().ReadText("saved/SavedScene.json"));
                DestroyLoadedProjectiles(scene_);

                engine.Audio().PlaySound("audio/loopTrack.wav", 0.5f, true);

                // reinitialise physics and start scene
                scene_.InitialisePhysics(physicsSystem_);
                scene_.Start();

                LOG_INFO("Reloaded saved scene");
            }
            else
            {
                LOG_WARN("No saved scene found");
            }
        }

        if (currentLevel == "scenes/Level1.json")
        {
            auto& platform = scene_.Objects()[5];
            auto platformTransform = platform.get()->GetComponent<engine4::Transform>();
            auto platformPhysics = platform.get()->GetComponent<engine4::PhysicsComponent>();

            float pos[2] = { platformTransform->GetPosition().x, platformTransform->GetPosition().y };

            if (ImGui::SliderFloat("Platform X Position", &pos[0], 648.f, 1000.f))
            {
                physicsSystem_.SetPosition(*platformPhysics, *platformTransform, b2Vec2(pos[0], pos[1]), b2Vec2(300, 64));
            }

            if (ImGui::SliderFloat("Platform Y Position", &pos[1], 0.f, 1000.f))
            {
                physicsSystem_.SetPosition(*platformPhysics, *platformTransform, b2Vec2(pos[0], pos[1]), b2Vec2(300, 64));
            }

            float rotation = platformTransform->GetRotation();

            if (ImGui::SliderFloat("Platform Rotation", &rotation, -180.f, 180.f))
            {
                platformTransform->SetRotation(rotation);
                b2Body_SetTransform(platformPhysics->bodyId, b2Vec2(pos[0] + 150.f, pos[1] + 32.f), b2MakeRot(rotation * engine4::deg2rad));
            }
        }

        if (ImGui::Button("Clear Projectiles")) { DestroyLoadedProjectiles(scene_); }

        if (ImGui::Button("Pause Loop Track")) { engine.Audio().PauseSound(1); }

        if (ImGui::Button("Resume Loop Track")) { engine.Audio().ResumeSound(1); }

        if (ImGui::SliderFloat("Camera Zoom Amount", &cameraZoom, 0.1f, 10.0f)) { camera.SetZoom(cameraZoom); }

        ImGui::End();
    }

    void DemoGame::Stop(engine4::Engine& engine) 
    {
        // clear and shut down physics events
        physicsSystem_.ClearContactEvents();
        scene_.ShutdownPhysics(physicsSystem_);

        scene_ = engine4::Scene{}; // Release components and textures before clearing resources.
        engine.Resources().Clear();

        engine.Audio().Shutdown();

        // unmount all files
        engine.FileSystem().Unmount("dirAssets");
        engine.FileSystem().Unmount("zipAssets");
        engine.FileSystem().Unmount("saved");
        engine.FileSystem().Unmount("audio");
        engine.FileSystem().Unmount("scenes");
        engine.FileSystem().Unmount("textures");
    }

}
