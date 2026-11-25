#pragma once

#include "engine4/GameObject.h"
#include "engine4/Transform.h"
#include <engine4/Engine.h>
#include <engine4/Texture.h>
#include <engine4/Input.h>
#include "engine4/PhysicsSystem.h"
#include "Engine4/Scene.h"
#include <Engine4/Camera.h>

#include <memory> 
#include <cstdint>

#include "../Components/PlayerController.h"

#include "../Systems/CollisionSystem.h"

namespace engine4game {

   //Extends from the Engine's Application class.
   class DemoGame final : public engine4::Application {
   public:
       DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept;

       bool Start(engine4::Engine& engine) override;
       void FixedUpdate(engine4::Engine& engine, float seconds) override;
       void Render(engine4::Engine& engine) override;
	   void RenderImGui(engine4::Engine& engine);
       void Stop(engine4::Engine& engine) override;

   private:
	   engine4::Input input;

	   engine4game::CollisionSystem collisionSystem_;
	   engine4::PhysicsSystem physicsSystem_;
	   engine4::Scene scene_;
       engine4::Camera camera;

       float previousTime_ = 0.0f;
       float currentTime_ = 0.0f;
       int counter = 0;
   };

}
