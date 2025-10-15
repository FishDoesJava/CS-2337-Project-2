#include "Creature.h"
#include "MoveInfo.h"

class Ant : public Creature {
public:
    char move(const MoveInfo& info) override;
    char breed(const MoveInfo& info) override;
};
