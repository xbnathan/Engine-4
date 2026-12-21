#pragma once

namespace engine4game 
{
    class HealthComponent : public engine4::Component
    {
    private:
        float health = 100.0f;

    public:
        explicit HealthComponent(engine4::GameObject& owner) : engine4::Component(owner) {}

        // reduce health when object takes damage
        void TakeDamage(float damage)
        {
            health -= damage;
            if (health < 0.0f) health = 0.0f;
        }

        std::string GetTypeName() const override { return "HealthComponent"; }

        void SetHealth(float healthVal) { health = healthVal; }

        float GetHealth() { return health; }
    };

}