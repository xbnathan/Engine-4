#pragma once

#include <Engine4/SceneManagement/Scene.h>
#include <Engine4/Rendering/SpriteComponent.h>

#include "Components/PlayerController.h"
#include "Components/HealthComponent.h"
#include "Components/DamageComponent.h"
#include "Components/CheckpointComponent.h"
#include "Components/EnemyComponent.h"
#include "Components/ProjectileComponent.h"


namespace engine4game 
{
    // extends from engine's application class
    class DemoGame final : public engine4::Application {
    public:
        DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept;

        bool Start(engine4::Engine& engine) override;
        void FixedUpdate(engine4::Engine& engine, float seconds) override;
        void HandleInput(engine4::Engine& engine);
        void Render(engine4::Engine& engine) override;
        void RenderImGui(engine4::Engine& engine);
        void Stop(engine4::Engine& engine) override;

    private:

        engine4::PhysicsSystem physicsSystem_;
        engine4::Scene scene_;
        engine4::Camera camera;

        // stores currently loaded level and checkpoint
        std::string currentLevel = "scenes/Level1.json";
        int activeCheckpointNumber = 0;

        // keeps track of enemy IDs
        int nextEnemyID = 1;

        float cameraZoom = 1.f;
    };
}