#pragma once

namespace engine4game 
{
    class CheckpointComponent : public engine4::Component
    {
    private:
        int checkpointNumber = 1;

    public:
        explicit CheckpointComponent(engine4::GameObject& owner) : engine4::Component(owner) {}

        std::string GetTypeName() const override { return "CheckpointComponent"; }

        int GetCheckpointNumber() const { return checkpointNumber; }

        // set checkpoint number
        void SetCheckpointNumber(int number) { checkpointNumber = number; }
    };

}