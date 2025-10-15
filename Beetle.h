#include "Creature.h"

class Beetle : public Creature {
public:
    char move(const MoveInfo& info) override;
    char breed(const MoveInfo& info) override;
};

