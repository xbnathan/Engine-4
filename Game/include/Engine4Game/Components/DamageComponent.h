#pragma once

namespace engine4game {

    class DamageComponent : public engine4::Component
    {
    private:
        float damage = 10.0f;

    public:
        explicit DamageComponent(engine4::GameObject& owner) : engine4::Component(owner) {}

        std::string GetTypeName() const override { return "DamageComponent"; }

        // set damage values
        void SetDamage(float damageVal) { damage = damageVal; }

        float GetDamage() { return damage; }
    };

}