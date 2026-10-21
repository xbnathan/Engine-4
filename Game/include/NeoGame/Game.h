#pragma once

#include "Neo/GameObject.h"
#include "Neo/Transform.h"
#include "../Components/PlayerController.h"
#include <Neo/Engine.h>
#include <Neo/Texture.h>
#include <memory> 

#include <cstdint>

namespace neogame {

   //Extends from the Engine's Application class.
   class DemoGame final : public neo::Application {
   public:
       DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept;

       bool Start(neo::Engine& engine) override;
       void FixedUpdate(neo::Engine& engine, float seconds) override;
       void Render(neo::Engine& engine) override;
       void Stop(neo::Engine& engine) override;

   private:
       std::uint8_t red_;
       std::uint8_t green_;
       std::uint8_t blue_;

       neo::Texture* texture = nullptr;

       neo::GameObject player_;
       neogame::PlayerController* playerController_ = nullptr;

       float previousTime_ = 0.0f;
       float currentTime_ = 0.0f;
   };

}
